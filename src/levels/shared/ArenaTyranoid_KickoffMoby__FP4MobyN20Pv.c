/* ArenaTyranoid_KickoffMoby__FP4MobyN20Pv -- 864 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an arena tyranoid: registers it with its enemy controller, picks the
 * entrance state of the current arena, links it into the dynamic world grid
 * and scales up the large variety.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/Amoeboid_Spawn__FP4Moby.c.
 */

typedef struct Moby Moby;
typedef struct Navigate Navigate;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int field_0C;                           /* 0x0C */
    int field_10;                           /* 0x10 */
    int field_14;                           /* 0x14 */
    char pad_18[0x8];
    unsigned int nameHash;                  /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x28];
    unsigned int nameHash;                  /* 0x30 */
    char pad_34[0x17];
    unsigned char field_4B;                 /* 0x4B */
} MobyType;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xB];
    unsigned char isLarge;                  /* 0x0F */
    Moby *owner;                            /* 0x10 */
    struct WorldGridTransientLink **prev;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct State {
    int f0;                                 /* 0x00 */
    int f4;                                 /* 0x04 */
    const void *vtbl;                       /* 0x08 */
    char pad_0C[0x20];
} State;

typedef struct TyranoidState {
    char pad_000[0x8];
    WorldGridTransientLink link;            /* 0x008 */
    Moby *controller;                       /* 0x020 */
    char pad_024[0x1C];
    int controllerSlot;                     /* 0x040 */
    char pad_044[0x3C];
    unsigned char active;                   /* 0x080 */
    char pad_081[0x3];
    StateMachine machine;                   /* 0x084 */
    char pad_098[0xC0];
    State swarm;                            /* 0x158 */
    char pad_184[0xC4];
    State enterPrison;                      /* 0x248 */
    State enterCafeteria;                   /* 0x274 */
    State enterYard;                        /* 0x2A0 */
    State enterShower;                      /* 0x2CC */
    State launchFromTube;                   /* 0x2F8 */
} TyranoidState;

struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x2];
    unsigned char field_47;                 /* 0x47 */
    char pad_48[0xC];
    Navigate *navigate;                     /* 0x54 */
    TyranoidState *state;                   /* 0x58 */
    char pad_5C[0x8];
    int flags;                              /* 0x64 */
    char pad_68[0x10];
    unsigned int collisionFlags;            /* 0x78 */
};

extern int G_levelId;
extern WorldGrid G_dynaGrid[];
extern const float D_L03_002D6168[];

extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy,
    Navigate *navigate, float radius, float height);
extern void SetEnemyControllerData__10ArenaSwarmP4MobyUi(State *self, Moby *controller, unsigned int slot);
extern void SetEnemyControllerData__10ArenaEnterP4MobyUi(State *self, Moby *controller, unsigned int slot);
extern void SetSpawnInfo__10ArenaEnterP4MobyPv(State *self, Moby *spawner, void *info);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void StartLaunch__23Tyranoid_LaunchFromTubePC4VEC4T1fff(State *self, const VEC4 *position,
    const VEC4 *direction, float time, float delay, float radius);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid,
    WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max, unsigned int attributes);
extern void Update__17ArenaStateMachinef(StateMachine *machine, float dt);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);

static __inline__ int IsLarge(VEC3 *min, VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, VEC3 *min, VEC3 *max,
    unsigned int attributes, int large)
{
    link->isLarge = large;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[large], link, min, max,
        attributes);
}

static __inline__ unsigned int GridAttributes(Moby *moby)
{
    MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int attributes;

    attributes = (base | 1) | (form->field_0C != 0 ? 0x80 : 0);
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->field_4B == 1) {
        attributes |= 0x800;
    }
    if (((unsigned int)moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ void LinkToGrid(Moby *moby, WorldGridTransientLink *link)
{
    VEC4 min;
    VEC4 max;
    unsigned int attributes = GridAttributes(moby) | 0x10;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby((VEC3 *)&min, (VEC3 *)&max, link->owner) != 0) {
        AddToGrid(link, (VEC3 *)&min, (VEC3 *)&max, attributes,
            IsLarge((VEC3 *)&min, (VEC3 *)&max));
    }
}

/* Brings the enemy in through one of the arena entrances. */
static __inline__ void EnterArena(TyranoidState *state, State *enter, Moby *spawner, void *info)
{
    SetSpawnInfo__10ArenaEnterP4MobyPv(enter, spawner, info);
    SetEnemyControllerData__10ArenaEnterP4MobyUi(enter, state->controller, state->controllerSlot);
    SetActiveState__12StateMachineP5State(&state->machine, enter);
}

int ArenaTyranoid_KickoffMoby__FP4MobyN20Pv(Moby *self, Moby *controller, Moby *spawner, void *info)
{
    TyranoidState *state = self->state;
    Navigate *navigate = self->navigate;
    int isBig = self->type->forms[self->form].nameHash == 0xB959F1EE;

    self->collisionFlags = (self->collisionFlags & 0xFFF0FFFF) | 0x20000;
    self->flags |= 0x40000;
    self->flags &= ~0x20;
    state->controller = controller;
    if (isBig) {
        state->controllerSlot = EnemyController_Add__FP4MobyT0P8Navigateff(controller, self,
            navigate, D_L03_002D6168[1], D_L03_002D6168[1]);
    } else {
        state->controllerSlot = EnemyController_Add__FP4MobyT0P8Navigateff(controller, self,
            navigate, D_L03_002D6168[0], D_L03_002D6168[0]);
    }
    SetEnemyControllerData__10ArenaSwarmP4MobyUi(&state->swarm, state->controller, state->controllerSlot);

    switch (G_levelId) {
    case 3:
        EnterArena(state, &state->enterPrison, spawner, info);
        break;
    case 9:
        if (spawner->type->nameHash == 0xBE6267E1) {
            SetActiveState__12StateMachineP5State(&state->machine, &state->launchFromTube);
            StartLaunch__23Tyranoid_LaunchFromTubePC4VEC4T1fff(&state->launchFromTube,
                &((MATRIX4 *)info)->row[3], &((MATRIX4 *)info)->row[2], 0.55f, 0.45f, D_L03_002D6168[0]);
        } else {
            EnterArena(state, &state->enterCafeteria, spawner, info);
        }
        break;
    case 14:
    case 25:
        EnterArena(state, &state->enterYard, spawner, info);
        break;
    case 21:
        EnterArena(state, &state->enterShower, spawner, info);
        break;
    default:
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return 0;
    }

    LinkToGrid(self, &state->link);
    state->active = 1;
    Update__17ArenaStateMachinef(&state->machine, 0.0f);
    if (isBig) {
        self->field_47 = 1;
        self->flags |= 0x800000;
        self->flags |= 0x40000;
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 1.8f, 1.8f, 1.8f);
    }
    return 1;
}
