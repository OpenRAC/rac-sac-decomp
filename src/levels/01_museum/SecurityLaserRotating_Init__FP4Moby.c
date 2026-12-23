/* SecurityLaserRotating_Init__FP4Moby -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a rotating security laser up: both beam ends start from its own position, it is
 * silent, switched off when its door is already open, and entered in the dynamic world grid.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SecurityLaserStatic_Init__FP4Moby.c.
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

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                    const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                     max, attributes);
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

/* One beam with its particle and line groups. */
typedef struct SecurityLaserBeam {
    char pad_000[0xC0];
    VEC3 from;                      /* 0x0C0 */
    VEC3 to;                        /* 0x0CC */
    char pad_0D8[0x19];
    unsigned char unk_F1;           /* 0x0F1 */
    char pad_0F2[0x22];
} SecurityLaserBeam;

typedef struct SecurityLaserState {
    void *params;                   /* 0x000 */
    SecurityLaserBeam beam;         /* 0x004 */
    VEC3 center;                    /* 0x118 */
    SoundHandle sound;              /* 0x124 */
    VEC3 normal;                    /* 0x128 */
    WorldGridTransientLink link;    /* 0x134 */
} SecurityLaserState;

extern const VEC3 G_UpVector;
extern SoundHandle G_invalidSoundHandle;
extern int GLOBALVARS_IsDoorOpen__FUi(unsigned int door);
extern void SecurityLaserBeam_InitScorchMoving__FP17SecurityLaserBeam(SecurityLaserBeam *beam);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int SecurityLaserRotating_Init__FP4Moby(Moby *self)
{
    SecurityLaserState *state = self->state;

    CopyVec3(&state->beam.from, (VEC3 *)&self->matrix.row[3]);
    CopyVec3(&state->beam.to, (VEC3 *)&self->matrix.row[3]);
    state->beam.to.x += 20.0f;
    CopyVec3(&state->center, (VEC3 *)&self->matrix.row[3]);
    SecurityLaserBeam_InitScorchMoving__FP17SecurityLaserBeam(&state->beam);
    CopyVec3(&state->normal, &G_UpVector);
    state->sound = G_invalidSoundHandle;
    if (GLOBALVARS_IsDoorOpen__FUi(self->door)) {
        self->mode = 2;
        self->drawFlags = ~4;
    } else {
        self->mode = 0;
        self->drawFlags = ~1;
    }
    InitTransient(&state->link, self);
    AddTransient(&state->link, GetCollisionAttributes(self) | 0x10);
    return 1;
}
