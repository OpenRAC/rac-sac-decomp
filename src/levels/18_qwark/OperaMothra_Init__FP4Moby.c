/* OperaMothra_Init__FP4Moby -- 560 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the opera moth up: its wing swing, energy charge and health, its enemy
 * wave, its height and its entry in the dynamic world grid.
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
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x10];
    unsigned int field_78_0 : 16;   /* 0x78 */
    unsigned int field_78_16 : 4;
    unsigned int field_78_20 : 12;
} Moby;

/* A moving object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(
    WorldGrid *grid, WorldGridIntersectResult *link, const VEC3 *min, const VEC3 *max,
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
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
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

static __inline__ void InsertLink(WorldGridIntersectResult *link, const VEC3 *min,
                                  const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddLink(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct EnergyChargeGroup {
    char pad_00[0x10C];
} EnergyChargeGroup;

typedef struct EnergyChargeConfig EnergyChargeConfig;

typedef struct MothraParams {
    MobyLink wave;                  /* 0x00 */
} MothraParams;

typedef struct SOUND_HANDLE {
    int id;                         /* 0x00 */
} SOUND_HANDLE;

typedef struct MothraState {
    float health;                   /* 0x000 */
    char pad_004[4];
    WorldGridIntersectResult link;  /* 0x008 */
    char pad_010[0x48];
    EnergyChargeGroup charge;       /* 0x058 */
    Moby *leftWing;                 /* 0x164 */
    Moby *rightWing;                /* 0x168 */
    float swing;                    /* 0x16C */
    float swingRate;                /* 0x170 */
    float baseHeight;               /* 0x174 */
    int unk_178;                    /* 0x178 */
    SOUND_HANDLE sound_17C;         /* 0x17C */
    SOUND_HANDLE sound_180;         /* 0x180 */
    unsigned char unk_184;          /* 0x184 */
    char pad_185;
    unsigned char flapDirection;    /* 0x186 */
    unsigned char unk_187;          /* 0x187 */
} MothraState;

typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char enemyCount;       /* 0x68 */
} EnemyWaveState;

/* A single integer setting of the moth. */
typedef struct MothraTunable {
    int value;                      /* 0x00 */
} MothraTunable;

extern SOUND_HANDLE G_invalidSoundHandle;
extern int G_levelId;
extern MothraTunable D_L18_00214440;
extern MothraTunable D_L18_00214450;
extern const EnergyChargeConfig D_L18_0024CF58;
extern void EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(
    EnergyChargeGroup *group, const EnergyChargeConfig *config, int count);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*callback)(Moby *));

static __inline__ void InitLink(WorldGridIntersectResult *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->index = 0xFFFF;
}

int OperaMothra_Init__FP4Moby(Moby *self)
{
    MothraState *state = self->state;
    MothraParams *params = self->params;

    state->leftWing = 0;
    state->rightWing = 0;
    state->swing = 0.0f;
    state->swingRate = 1.0f;
    state->baseHeight = self->pos.y;
    state->unk_178 = 0;
    state->unk_184 = 0;
    state->sound_17C = G_invalidSoundHandle;
    state->sound_180 = G_invalidSoundHandle;
    state->flapDirection = 0;
    state->unk_187 = 1;
    EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(&state->charge, &D_L18_0024CF58,
                                                                          D_L18_00214440.value);
    state->health = ENEMYSTATS_GetHealth__FUiUib(0x2C8CCAC4, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0)
        && ((EnemyWaveState *)params->wave.moby->state)->enemyCount < 12)
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, self, 0);
    self->pos.y = 20.0f;
    InitLink(&state->link, self);
    AddLink(&state->link, GetCollisionAttributes(self) | 0x1000);
    D_L18_00214450.value = 0;
    self->field_78_16 = 1;
    return 1;
}
