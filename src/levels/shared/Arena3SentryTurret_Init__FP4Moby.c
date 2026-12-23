/* Arena3SentryTurret_Init__FP4Moby -- 548 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the turret, enters it in the dynamic world grid, and resets its
 * state with the current matrix as the rest pose.
 * Adapted from rac-sac-decomp src/levels/shared/Lvl07Generator_Init__FP4Moby.c.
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

typedef struct MobyLink {
    unsigned int id;                /* 0x00 */
} MobyLink;

typedef struct TurretParams {
    MobyLink links[2];              /* 0x00 */
} TurretParams;

typedef struct TurretState {
    WorldGridIntersectResult link;  /* 0x00 */
    MATRIX4 restMatrix;             /* 0x08 */
    int fireMode;                   /* 0x48 */
    int projectileType;             /* 0x4C */
    float yaw;                      /* 0x50 */
    float pitch;                    /* 0x54 */
    int field_58;                   /* 0x58 */
    int field_5C;                   /* 0x5C */
    Moby *target;                   /* 0x60 */
    char pad_64[0x9C];
    int field_100;                  /* 0x100 */
    int field_104;                  /* 0x104 */
    int field_108;                  /* 0x108 */
    int field_10C;                  /* 0x10C */
    unsigned int blockedShots;      /* 0x110 */
    char pad_114[4];
    unsigned char on;               /* 0x118 */
    unsigned char activating;       /* 0x119 */
} TurretState;

extern unsigned char D_L14_00294A08;
extern unsigned char D_L14_00294A09;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int optional);

/* Copies a matrix with its up row first. */
static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

int Arena3SentryTurret_Init__FP4Moby(Moby *self)
{
    TurretParams *params = self->params;
    TurretState *state = self->state;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->links[0], 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->links[1], 0);
    InitStatic(&state->link, self);
    AddStatic(&state->link, GetCollisionAttributes(self) | 0x10);
    CopyMatrix(&state->restMatrix, &self->matrix);
    state->yaw = 0.0f;
    state->pitch = 0.0f;
    state->fireMode = 3;
    state->field_58 = 0;
    state->field_5C = 0;
    state->projectileType = 0;
    state->on = 0;
    state->activating = 0;
    state->target = 0;
    state->field_104 = 0;
    state->field_100 = 0;
    state->field_108 = 0;
    state->field_10C = 0;
    state->blockedShots = 0;
    D_L14_00294A09 = D_L14_00294A08;
    return 1;
}
