/* ArenaMaceGladiator_KickoffMoby__FP4MobyN20Pv -- 1016 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a spawned mace gladiator: registers it with its enemy controller, picks the
 * entrance of the current arena, enters it in the dynamic world grid and shows the
 * parts of its variant. The giant model is also scaled up.
 * Adapted from rac-sac-decomp src/levels/03_prison/ArenaHunterDrone_Moved__FP4Moby.c.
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
    unsigned int modelHash;         /* 0x20 */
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
    unsigned char scaled;           /* 0x47 */
    char pad_48[0xC];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    int flags;                      /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

typedef struct Navigate {
    char pad_00[0x34];
    unsigned int visibilityGroup;   /* 0x34 */
} Navigate;

typedef struct StateMachine {
    char pad_00[0xB4];
} StateMachine;

typedef struct ArenaMeleeEtiquette {
    char pad_00[0x1A8];
} ArenaMeleeEtiquette;

typedef struct ArenaEnter {
    char pad_00[0x2C];
} ArenaEnter;

typedef struct MaceGladiatorState {
    char pad_000[8];
    WorldGridTransientLink link;    /* 0x008 */
    Moby *controller;               /* 0x020 */
    unsigned int controllerSlot;    /* 0x024 */
    char pad_028[3];
    unsigned char unk_02B;          /* 0x02B */
    char pad_02C[4];
    StateMachine machine;           /* 0x030 */
    ArenaMeleeEtiquette melee;      /* 0x0E4 */
    ArenaEnter enterPrison;         /* 0x28C */
    ArenaEnter enterCafeteria;      /* 0x2B8 */
    ArenaEnter enterArena3;         /* 0x2E4 */
    ArenaEnter enterLevel21;        /* 0x310 */
} MaceGladiatorState;

extern int G_levelId;
extern float D_L03_002D5038;
extern float D_L03_002D503C;

extern unsigned int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy,
                                                               Navigate *navigate, float radius,
                                                               float height);
extern void EnemyController_StartChase__FP4MobyUi(Moby *controller, unsigned int slot);
extern void SetEnemyControllerData__19ArenaMeleeEtiquetteP4MobyUi(ArenaMeleeEtiquette *self,
                                                                  Moby *controller,
                                                                  unsigned int slot);
extern void SetEnemyControllerData__10ArenaEnterP4MobyUi(ArenaEnter *self, Moby *controller,
                                                         unsigned int slot);
extern void SetSpawnInfo__10ArenaEnterP4MobyPv(ArenaEnter *self, Moby *spawner, void *info);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, void *state);
extern void Update__17ArenaStateMachinef(StateMachine *machine, float dt);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group,
                                                 int flag);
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

/* Hands the spawn data to an entrance state and makes it the active one. */
static __inline__ void EnterArena(MaceGladiatorState *state, ArenaEnter *enter, Moby *spawner,
                                  void *spawnInfo)
{
    SetSpawnInfo__10ArenaEnterP4MobyPv(enter, spawner, spawnInfo);
    SetEnemyControllerData__10ArenaEnterP4MobyUi(enter, state->controller, state->controllerSlot);
    SetActiveState__12StateMachineP5State(&state->machine, enter);
}

int ArenaMaceGladiator_KickoffMoby__FP4MobyN20Pv(Moby *self, Moby *controller, Moby *spawner,
                                                 void *spawnInfo)
{
    MaceGladiatorState *state = self->state;
    Navigate *navigate = self->params;
    int isGiant = self->type->forms[self->form].modelHash == 0x51798081;

    state->controller = controller;
    if (isGiant)
        state->controllerSlot = EnemyController_Add__FP4MobyT0P8Navigateff(
            controller, self, navigate, D_L03_002D503C, D_L03_002D503C);
    else
        state->controllerSlot = EnemyController_Add__FP4MobyT0P8Navigateff(
            controller, self, navigate, D_L03_002D5038, D_L03_002D5038);
    SetEnemyControllerData__19ArenaMeleeEtiquetteP4MobyUi(&state->melee, state->controller,
                                                          state->controllerSlot);

    switch (G_levelId) {
    case 3:
        EnterArena(state, &state->enterPrison, spawner, spawnInfo);
        break;
    case 9:
        EnterArena(state, &state->enterCafeteria, spawner, spawnInfo);
        break;
    case 14:
    case 25:
        EnterArena(state, &state->enterArena3, spawner, spawnInfo);
        break;
    case 21:
        EnterArena(state, &state->enterLevel21, spawner, spawnInfo);
        break;
    default:
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return 0;
    }

    AddTransient(&state->link, GetCollisionAttributes(self) | 0x10);
    state->unk_02B = 1;

    switch (navigate->visibilityGroup) {
    case 0:
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 2, 1);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 5, 0);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 3, 0);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 4, 0);
        break;
    case 1:
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 3, 1);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 2, 0);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 5, 0);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 4, 0);
        break;
    case 2:
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 5, 1);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 2, 0);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 3, 0);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 4, 0);
        break;
    }

    self->flags = (self->flags | 0x40000) & ~0x20;
    EnemyController_StartChase__FP4MobyUi(state->controller, state->controllerSlot);
    Update__17ArenaStateMachinef(&state->machine, 0.0f);

    if (isGiant) {
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 4, 1);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 2, 0);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 3, 0);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 5, 0);
        self->flags |= 0x800000;
        self->scaled = 1;
        self->flags |= 0x40000;
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 1.5f, 1.5f, 1.5f);
    }
    return 1;
}
