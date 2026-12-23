/* ArenaSpiderBot_KickoffMoby__FP4MobyN20Pv -- 744 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a spider bot in the arena: registers it with the enemy controller,
 * picks the entrance that belongs to the level, enters it in the dynamic world
 * grid and scales up the large variant.
 *
 * Adapted from rac-sac-decomp src/levels/05_giant/ZillaBotCapacitor_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int nameHash;          /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    unsigned char field_47;         /* 0x47 */
    char pad_48[0xC];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[0x10];
    unsigned int field_78_0 : 16;   /* 0x78 */
    unsigned int field_78_16 : 4;
    unsigned int field_78_20 : 12;
} Moby;

/* A moving object's entry in the world grid. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                         /* 0x0E */
    unsigned char grid;                         /* 0x0F */
    const Moby *owner;                          /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct Navigate Navigate;
typedef struct State State;

typedef struct ArenaStateMachine {
    char pad_00[0x1A0];
} ArenaStateMachine;

typedef struct ArenaMoveAndFight {
    char pad_00[0x104];
} ArenaMoveAndFight;

typedef struct ArenaEnter {
    char pad_00[0x2C];
} ArenaEnter;

typedef struct SpiderBotState {
    char pad_000[8];
    WorldGridTransientLink link;    /* 0x008 */
    Moby *controller;               /* 0x020 */
    char pad_024[0x1C];
    unsigned int enemyId;           /* 0x040 */
    char pad_044[8];
    unsigned char active;           /* 0x04C */
    char pad_04D[0xDB];
    ArenaStateMachine machine;      /* 0x128 */
    ArenaMoveAndFight moveAndFight; /* 0x2C8 */
    ArenaEnter enterPrison;         /* 0x3CC */
    ArenaEnter enterCafeteria;      /* 0x3F8 */
    ArenaEnter enterYard;           /* 0x424 */
} SpiderBotState;

extern const float D_L03_002D5B44;
extern const float D_L03_002D5B40;
extern unsigned int G_levelId;
extern WorldGrid G_dynaGrid[];

extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy,
                                                      Navigate *navigate, float radius,
                                                      float height);
extern void SetEnemyControllerData__17ArenaMoveAndFightP4MobyUi(ArenaMoveAndFight *self,
                                                                Moby *controller,
                                                                unsigned int enemyId);
extern void SetSpawnInfo__10ArenaEnterP4MobyPv(ArenaEnter *self, Moby *spawner, void *info);
extern void SetEnemyControllerData__10ArenaEnterP4MobyUi(ArenaEnter *self, Moby *controller,
                                                         unsigned int enemyId);
extern void SetActiveState__12StateMachineP5State(ArenaStateMachine *machine, State *state);
extern void Update__17ArenaStateMachinef(ArenaStateMachine *machine, float dt);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y,
                                                              float z);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, ((unsigned int)moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

/* Makes one of the entrances the first state of the enemy. */
static __inline__ void StartEntrance(SpiderBotState *state, ArenaEnter *enter, Moby *spawner,
                                     void *spawnInfo)
{
    SetSpawnInfo__10ArenaEnterP4MobyPv(enter, spawner, spawnInfo);
    SetEnemyControllerData__10ArenaEnterP4MobyUi(enter, state->controller, state->enemyId);
    SetActiveState__12StateMachineP5State(&state->machine, (State *)enter);
}

int ArenaSpiderBot_KickoffMoby__FP4MobyN20Pv(Moby *self, Moby *controller, Moby *spawner, void *spawnInfo)
{
    SpiderBotState *state = self->state;
    Navigate *navigate = self->params;
    int isLarge = self->type->forms[self->form].nameHash == 0x678A6238;

    state->controller = controller;
    if (isLarge)
        state->enemyId = EnemyController_Add__FP4MobyT0P8Navigateff(controller, self, navigate,
                                                                    D_L03_002D5B44, D_L03_002D5B44);
    else
        state->enemyId = EnemyController_Add__FP4MobyT0P8Navigateff(controller, self, navigate,
                                                                    D_L03_002D5B40, D_L03_002D5B40);
    SetEnemyControllerData__17ArenaMoveAndFightP4MobyUi(&state->moveAndFight, state->controller,
                                                        state->enemyId);

    switch (G_levelId) {
    case 3:
        StartEntrance(state, &state->enterPrison, spawner, spawnInfo);
        break;
    case 9:
        StartEntrance(state, &state->enterCafeteria, spawner, spawnInfo);
        break;
    case 14:
    case 25:
        StartEntrance(state, &state->enterYard, spawner, spawnInfo);
        break;
    default:
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return 0;
    }

    AddTransient(&state->link, GetCollisionAttributes(self) | 0x10);
    state->active = 1;
    self->field_78_16 = 2;
    self->flags |= 0x40000;
    self->flags &= ~0x20;
    Update__17ArenaStateMachinef(&state->machine, 0.0f);

    if (isLarge) {
        self->field_47 = 1;
        self->flags |= 0x800000;
        self->flags |= 0x40000;
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 1.5f, 1.5f, 1.5f);
    }
    return 1;
}
