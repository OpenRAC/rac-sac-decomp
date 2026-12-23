/* LockShield_Init__FP4Moby -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a lock's shield up: resolves its links, enters it in the dynamic world grid, joins
 * the enemy wave that takes it down and creates its energy field.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaWeightDispenser_Init__FP4Moby.c.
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
    char pad_08[0x28];
    unsigned int id;                /* 0x30 */
    char pad_34[0x17];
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
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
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

static __inline__ void InsertStatic(WorldGridIntersectResult *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitStatic(WorldGridIntersectResult *link, const Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
    link->cell = 0xFFFF;
}

static __inline__ void AddStatic(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertStatic(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct EnergyFieldGroup {
    char pad_00[0x1C];
} EnergyFieldGroup;

typedef struct EnergyFieldConfig EnergyFieldConfig;

typedef struct LockShieldParams {
    MobyLink wave;                  /* 0x00 */
    MobyLink lock;                  /* 0x04 */
} LockShieldParams;

typedef struct LockShieldState {
    WorldGridIntersectResult link;  /* 0x00 */
    EnergyFieldGroup field;         /* 0x08 */
    int sound;                      /* 0x24 */
} LockShieldState;

#define ENEMY_WAVE_ID 0x1338F3CE

extern int G_invalidSoundHandle;
/* Material shared by all the shields. */
typedef struct MaterialRef {
    unsigned int id;                /* 0x00 */
} MaterialRef;

extern MaterialRef D_L28_0020509C;
extern const EnergyFieldConfig D_L28_0023C828;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void LockShield_Deactivate__FP4Moby(Moby *self);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *member, void (*finished)(Moby *));
extern void EnergyField_CreateGroup__FP16EnergyFieldGroupPC17EnergyFieldConfigi(
    EnergyFieldGroup *group, const EnergyFieldConfig *config, int material);

int LockShield_Init__FP4Moby(Moby *self)
{
    LockShieldParams *params = self->params;
    LockShieldState *state = self->state;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0))
        return 0;
    MOBY_InitMobyLink__FP8MobyLinkb(&params->lock, 0);
    InitStatic(&state->link, self);
    AddStatic(&state->link, GetCollisionAttributes(self) | 0x10);
    if (params->wave.moby->type->id == ENEMY_WAVE_ID)
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, self,
                                           LockShield_Deactivate__FP4Moby);
    self->flags |= 0x20;
    EnergyField_CreateGroup__FP16EnergyFieldGroupPC17EnergyFieldConfigi(
        &state->field, &D_L28_0023C828, D_L28_0020509C.id);
    state->sound = G_invalidSoundHandle;
    return 1;
}
