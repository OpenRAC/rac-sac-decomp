/* KudzuJumpPad_Init__FP4Moby -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a kudzu jump pad up: resolves its two linked mobys, then either shrinks and
 * hides the pad until it grows or enters it in the dynamic world grid.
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
    char pad_5C[8];
    unsigned int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A static object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const Moby *owner;              /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

/* A reference to another moby. */
typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct KudzuJumpPadParams {
    MobyLink target;                /* 0x00 */
    char pad_04[4];
    MobyLink base;                  /* 0x08 */
} KudzuJumpPadParams;

typedef struct KudzuJumpPadState {
    WorldGridIntersectResult link;  /* 0x00 */
    float baseScale;                /* 0x08 */
    float scale;                    /* 0x0C */
} KudzuJumpPadState;

extern WorldGrid G_dynaGrid[];
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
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

static __inline__ void InitLink(WorldGridIntersectResult *link, int kind, const Moby *owner)
{
    link->index = 0xFFFF;
    link->kind = kind;
    link->owner = owner;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddLink(WorldGridIntersectResult *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertLink(link, &min, &max, attributes, SelectGrid(&min, &max));
}

static __inline__ void ScaleRow(VEC4 *row, float scale)
{
    row->x *= scale;
    row->y *= scale;
    row->z *= scale;
}

static __inline__ void ScaleMoby(Moby *moby, float scale)
{
    ScaleRow(&moby->matrix.row[0], scale);
    ScaleRow(&moby->matrix.row[1], scale);
    ScaleRow(&moby->matrix.row[2], scale);
}

int KudzuJumpPad_Init__FP4Moby(Moby *self)
{
    KudzuJumpPadParams *params = self->params;
    KudzuJumpPadState *state = self->state;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->target, 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->base, 0))
        return 0;

    InitLink(&state->link, 2, self);
    if (self->mode == 2) {
        state->scale = 0.1f;
        state->baseScale = 0.2f;
        ScaleMoby(self, state->scale);
        ScaleMoby(params->base.moby, state->baseScale);
        self->flags |= 0x20;
        params->base.moby->flags |= 0x20;
    } else {
        AddLink(&state->link, GetCollisionAttributes(self));
    }
    return 1;
}
