/* Arena3DodgeballCannon_Init__FP4Moby -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a dodgeball cannon up: remembers the direction it faces, readies its reticle and enters it
 * in the dynamic world grid.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;                    /* 0x00 */
    unsigned char kind;                     /* 0x02 */
    unsigned char grid;                     /* 0x03 */
    const Moby *owner;                      /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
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

static __inline__ void InitStaticKind(WorldGridIntersectResult *link, int kind, const Moby *owner)
{
    link->kind = kind;
    link->cell = 0xFFFF;
    link->owner = owner;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddStatic(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertStatic(link, &min, &max, attributes, SelectGrid(&min, &max));
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

typedef struct ReticleParams ReticleParams;

typedef struct CannonState {
    WorldGridIntersectResult link;          /* 0x00 */
    VEC3 forward;                           /* 0x08 */
    char pad_14[4];
    int field_18;                           /* 0x18 */
    char pad_1C[4];
    int field_20;                           /* 0x20 */
    int field_24;                           /* 0x24 */
    char reticle[4];                        /* 0x28 */
} CannonState;

extern const ReticleParams D_L14_002D3F00;
extern int Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(void *reticle, int type, u32 a, u32 b, const ReticleParams *params);

int Arena3DodgeballCannon_Init__FP4Moby(Moby *self)
{
    CannonState *state = self->state;

    Copy3(&state->forward, (const VEC3 *)&self->matrix.forward);
    state->field_24 = 0;
    state->field_20 = 0;
    state->field_18 = 0;
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(state->reticle, 7, 0x106, 0, &D_L14_002D3F00);
    InitStaticKind(&state->link, 2, self);
    AddStatic(&state->link, GetCollisionAttributes(self) | 0x1010);
    return 1;
}
