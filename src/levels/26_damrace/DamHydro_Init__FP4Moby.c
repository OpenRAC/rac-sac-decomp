/* DamHydro_Init__FP4Moby -- 516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the hydro generator up, when it is linked to its three partners of the
 * expected types: clears its state and its sound, enters it in the dynamic
 * world grid and marks it.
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

typedef struct SoundHandle { int id; } SoundHandle;
typedef struct HydroType { int id; char pad04[0x2C]; unsigned hash; } HydroType;
typedef struct HydroParams { Moby *turbine; int pad04[2]; Moby *first; Moby *second; } HydroParams;

typedef struct HydroState {
    int count;                      /* 0x00 */
    VEC3 from;                      /* 0x04 */
    VEC3 to;                        /* 0x10 */
    WorldGridIntersectResult link;  /* 0x1C */
    SoundHandle sound;                      /* 0x24 */
} HydroState;

extern const SoundHandle G_invalidSoundHandle;
extern const VEC3 G_ZeroVector;
static __inline__ void SetSound(SoundHandle *out, const SoundHandle *in) { out->id = in->id; }
static __inline__ unsigned TypeHash(const Moby *moby) { return ((const HydroType *)moby->type)->hash; }
static __inline__ int TypeId(const Moby *moby) { return ((const HydroType *)moby->type)->id; }
static __inline__ void Copy(VEC3 *out, const VEC3 *in) { out->x = in->x; out->y = in->y; out->z = in->z; }

int DamHydro_Init__FP4Moby(Moby *self)
{
    HydroParams *params = self->params;
    HydroState *state = self->state;

    if (params->turbine == 0 || TypeHash(params->turbine) != 0xC469A500
        || params->first == 0 || TypeId(params->first) != 0x356B6804
        || params->second == 0 || TypeId(params->second) != 0x356B6804)
        return 0;
    state->count = 0;
    Copy(&state->from, &G_ZeroVector);
    Copy(&state->to, &G_ZeroVector);
    SetSound(&state->sound, &G_invalidSoundHandle);
    InitStatic(&state->link, self);
    AddStatic(&state->link, GetCollisionAttributes(self) | 0x400);
    self->mode = 0;
    self->flags |= 0x4000000;
    self->flags &= ~0x2000000;
    return 1;
}
