/* ArenaAmoeboidSmall_KickoffMoby__FP4MobyN20Pv -- 696 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a small arena amoeboid: registers it with the enemy controller, picks
 * the entrance of the current level or launches it out of a tube, and links it
 * into the dynamic world grid.
 */

typedef struct {
    float x;
    float y;
    float z;
} __attribute__((aligned(16))) VEC3;

typedef struct {
    char pad_00[0xC];
    int body;                               /* 0x0C */
    int field_10;
    int field_14;
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x28];
    unsigned int classId;                   /* 0x30 */
    char pad_34[0x17];
    unsigned char field_4B;
} MobyType;

struct Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;                     /* 0x0F */
    const struct Moby *owner;               /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct {
    char pad_00[0x2C];
} ArenaEnter;

typedef struct {
    char pad_00[0xA0];
} StateMachine;

typedef struct {
    char pad_00[0xBC];
} ArenaSwarm;

typedef struct {
    char pad_00[0x40];
} AmoeboidSmall_LaunchFromTube;

typedef struct {
    char pad_00[8];
    WorldGridTransientLink link;            /* 0x08 */
    struct Moby *controller;                /* 0x20 */
    char pad_24[0x1C];
    unsigned int controllerId;              /* 0x40 */
    char pad_44[3];
    unsigned char active;                   /* 0x47 */
    char pad_48[8];
    StateMachine machine;                   /* 0x50 */
    ArenaSwarm swarm;                       /* 0xF0 */
    ArenaEnter enter[4];                    /* 0x1AC */
    AmoeboidSmall_LaunchFromTube launch;    /* 0x25C */
} State;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                                /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0xF];
    void *navigate;                         /* 0x54 */
    State *state;                           /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern int G_levelId;
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, void *navigate, float radius, float height);
extern void SetSpawnInfo__10ArenaEnterP4MobyPv(ArenaEnter *self, Moby *spawner, void *info);
extern void SetEnemyControllerData__10ArenaEnterP4MobyUi(ArenaEnter *self, Moby *controller, unsigned int id);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, void *state);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Update__17ArenaStateMachinef(StateMachine *self, float dt);
extern void SetEnemyControllerData__10ArenaSwarmP4MobyUi(ArenaSwarm *self, Moby *controller, unsigned int id);
extern void StartLaunch__28AmoeboidSmall_LaunchFromTubePC4VEC4T1fff(AmoeboidSmall_LaunchFromTube *self, const VEC3 *position, const VEC3 *direction, float speed, float height, float time);

static __inline__ unsigned int GetGridAttributes(const Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int attributes = base | 0x81;
    int bit;

    if (form->body == 0) {
        attributes = plain;
    }
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->field_4B == 1) {
        attributes |= 0x800;
    }
    bit = ((unsigned int)moby->flags >> 3) & 1;
    if (bit != 0) {
        attributes |= 0x400;
    }
    return attributes | 0x10;
}

static __inline__ int IsLarge(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        int grid = IsLarge(&min, &max);

        link->grid = grid;
        WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, &min, &max, attributes);
    }
}

static __inline__ void Enter(State *state, ArenaEnter *enter, Moby *spawner, void *info)
{
    SetSpawnInfo__10ArenaEnterP4MobyPv(enter, spawner, info);
    SetEnemyControllerData__10ArenaEnterP4MobyUi(enter, state->controller, state->controllerId);
    SetActiveState__12StateMachineP5State(&state->machine, enter);
}

int ArenaAmoeboidSmall_KickoffMoby__FP4MobyN20Pv(Moby *self, Moby *controller, Moby *spawner, void *info)
{
    State *state = self->state;
    void *navigate = self->navigate;
    Moby *place = info;

    state->controller = controller;
    state->controllerId = EnemyController_Add__FP4MobyT0P8Navigateff(controller, self, navigate, 0.4f, 0.4f);
    SetEnemyControllerData__10ArenaSwarmP4MobyUi(&state->swarm, state->controller, state->controllerId);

    switch (G_levelId) {
    case 3:
        Enter(state, &state->enter[0], spawner, info);
        break;
    case 9:
        if (spawner->type->classId == 0xBE6267E1) {
            SetActiveState__12StateMachineP5State(&state->machine, &state->launch);
            StartLaunch__28AmoeboidSmall_LaunchFromTubePC4VEC4T1fff(&state->launch, &place->pos, &place->up, 0.55f, 0.45f, 0.4f);
        } else {
            Enter(state, &state->enter[1], spawner, info);
        }
        break;
    case 14:
    case 25:
        Enter(state, &state->enter[2], spawner, info);
        break;
    case 21:
        Enter(state, &state->enter[3], spawner, info);
        break;
    default:
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return 0;
    }

    AddToGrid(&state->link, GetGridAttributes(self));
    state->active = 1;
    self->flags |= 0x40000;
    self->flags &= ~0x20;
    Update__17ArenaStateMachinef(&state->machine, 0.0f);
    return 1;
}
