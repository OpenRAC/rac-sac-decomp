/* KickoffMoby__25HenchbotHighStakesContentP4MobyN21Pv -- 932 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters a henchbot into the arena: signs it up with the enemy, collision and target
 * controllers and the dynamic world grid, sets its navigation up and starts its state
 * machine. A henchbot that carries a card gets a random one, dealt in front of it.
 *
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1CellBridge_Init__FP4Moby.c.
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
    char pad_18[0x1C];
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
    char pad_47[0xD];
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

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct Navigate Navigate;
typedef struct CollisionVTable CollisionVTable;
typedef struct TEntryVTable TEntryVTable;
typedef struct HenchbotHighStakesContent HenchbotHighStakesContent;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct NavMeshUserData {
    unsigned char field_00[3];      /* 0x00 */
    unsigned char active;           /* 0x03 */
    int field_04;                   /* 0x04 */
} NavMeshUserData;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct ArenaGBEnterTable {
    char pad_00[4];
} ArenaGBEnterTable;

typedef struct EnemyEntry {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} EnemyEntry;

typedef struct EnemyControllerState {
    EnemyEntry entries[12];         /* 0x00 */
} EnemyControllerState;

typedef struct HenchbotState {
    char pad_00[8];
    WorldGridTransientLink link;    /* 0x08 */
    Moby *controller;               /* 0x20 */
    int controllerIndex;            /* 0x24 */
    int collisionIndex;             /* 0x28 */
    char pad_2C[0x20];
    NavMeshUserData navMesh;        /* 0x4C */
    Moby *target;                   /* 0x54 */
    Moby *card;                     /* 0x58 */
    int cardType;                   /* 0x5C */
    float field_60;                 /* 0x60 */
    int sound;                      /* 0x64 */
    StateMachine machine;           /* 0x68 */
    char pad_7C[0x168];
    ArenaGBEnterTable enterTable;   /* 0x1E4 */
} HenchbotState;

typedef struct HenchbotParams {
    char pad_00[0x34];
    Moby *targetController;         /* 0x34 */
    Moby *collisionController;      /* 0x38 */
    char pad_3C[4];
    unsigned char hasCard;          /* 0x40 */
} HenchbotParams;

extern const CollisionVTable D_L15_002982F8;
extern const TEntryVTable g_HenchbotHS_targetControllerVTBL;
extern const int D_L15_00298310[];
extern SOUND_ASSET_HANDLE D_L15_00397730[];
extern const VEC3 G_UpVector;

extern int rand(void);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy,
                                                      Navigate *navigate, float radius,
                                                      float height);
extern int CollisionController_Add__FP4MobyT0P8NavigatePC15CollisionVTable(
    Moby *controller, Moby *enemy, Navigate *navigate, const CollisionVTable *handlers);
extern void TargetController_AddEntry__FP4MobyT0PC12TEntryVTable(Moby *controller, Moby *moby,
                                                                const TEntryVTable *handlers);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *position);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby,
                                                                      int interfaceType,
                                                                      void *data);
extern void SetSpawnInfo__17ArenaGBEnterTableP4MobyPv(ArenaGBEnterTable *self, Moby *spawner,
                                                      void *data);
extern void SetEnemyControllerData__17ArenaGBEnterTableP4MobyUi(ArenaGBEnterTable *self,
                                                                Moby *controller,
                                                                unsigned int index);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, ArenaGBEnterTable *state);
extern void Update__12StateMachinef(StateMachine *machine, float dt);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
                                                const MATRIX4 *matrix, int n);
extern void HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(Moby *card, int type);
extern void HighStakesCard_DealCard__FP4MobyP4VEC3(Moby *card, VEC3 *position);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *handle,
                                                                 float volume, float pitch, int b,
                                                                 float distance, unsigned char c,
                                                                 int d);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void SubtractScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x - b->x * scale;
    out->y = a->y - b->y * scale;
    out->z = a->z - b->z * scale;
}

static __inline__ void ClearEntryFlags(Moby *controller, int index, int mask)
{
    EnemyControllerState *state = controller->state;
    EnemyEntry *entry = &state->entries[index];

    entry->flags &= ~mask;
}

static __inline__ int RandomBelow(int count)
{
    return rand() % count;
}

int KickoffMoby__25HenchbotHighStakesContentP4MobyN21Pv(
    HenchbotHighStakesContent *self, Moby *moby, Moby *controller, Moby *spawner, void *data)
{
    HenchbotState *state = moby->state;
    HenchbotParams *params = moby->params;

    state->card = 0;
    state->field_60 = -99.99f;
    state->controller = controller;
    state->controllerIndex = EnemyController_Add__FP4MobyT0P8Navigateff(
        controller, moby, (Navigate *)params, 0.4f, 0.4f);
    state->collisionIndex = CollisionController_Add__FP4MobyT0P8NavigatePC15CollisionVTable(
        params->collisionController, moby, (Navigate *)params, &D_L15_002982F8);
    ClearEntryFlags(state->controller, state->controllerIndex, 8);
    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&state->navMesh, &moby->matrix.row[3]);
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv((Navigate *)params, moby, 0, 0);
    TargetController_AddEntry__FP4MobyT0PC12TEntryVTable(params->targetController, moby,
                                                         &g_HenchbotHS_targetControllerVTBL);
    AddTransient(&state->link, GetCollisionAttributes(moby) | 0x10);
    state->navMesh.active = 1;
    moby->flags |= 0x40000;
    moby->flags &= ~0x20;
    moby->flags &= ~0x10;
    SetSpawnInfo__17ArenaGBEnterTableP4MobyPv(&state->enterTable, spawner, data);
    SetEnemyControllerData__17ArenaGBEnterTableP4MobyUi(&state->enterTable, state->controller,
                                                        state->controllerIndex);
    SetActiveState__12StateMachineP5State(&state->machine, &state->enterTable);
    Update__12StateMachinef(&state->machine, 0.0f);
    if (params->hasCard) {
        VEC3 position;

        state->card = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x4E76E7E8, 0x4E76E7E8, &moby->matrix, 0);
        if (state->card == 0)
            return 0;
        state->cardType = D_L15_00298310[RandomBelow(6)];
        HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(state->card, state->cardType);
        AddScaled(&position, (VEC3 *)&moby->matrix.row[3], (VEC3 *)&moby->matrix.row[2], 0.35f);
        SubtractScaled(&position, &position, &G_UpVector, -0.5f);
        HighStakesCard_DealCard__FP4MobyP4VEC3(state->card, &position);
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
            moby, D_L15_00397730, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    return 1;
}
