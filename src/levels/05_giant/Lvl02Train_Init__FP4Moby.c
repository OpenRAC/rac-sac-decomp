/* Lvl02Train_Init__FP4Moby -- 964 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the train on the first point of its curve, enters it in the dynamic world
 * grid and faces it towards the next point.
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

typedef struct CurvePoint {
    VEC3 pos;                       /* 0x00 */
    float unk_0C;                   /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int unk_00;                     /* 0x00 */
    CurvePoint *points;             /* 0x04 */
} Curve;

typedef struct CurveLink {
    Curve *curve;                   /* 0x00 */
    unsigned char point;            /* 0x04 */
} CurveLink;

struct Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;     /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                      /* 0x0E */
    unsigned char grid;                      /* 0x0F */
    const struct Moby *owner;                /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct TrainState {
    WorldGridTransientLink link;    /* 0x00 */
    unsigned char curvePoint;       /* 0x18 */
} TrainState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float posW;                     /* 0x3C */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    CurveLink *params;              /* 0x54 */
    TrainState *state;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern float sqrtf(float x);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

extern const VEC3 G_UpVector;
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);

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

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->owner = owner;
    link->kind = 2;
    link->previous = 0;
    link->next = 0;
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

static __inline__ void CopyVector(VEC3 *to, const VEC3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSquared < 0.00000095367432f)
        return;
    scale = 1.0f / sqrtf(lengthSquared);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/* Turns a moby to face a point, given an up direction. */
static __inline__ void LookAt(Moby *moby, const VEC3 *target, const VEC3 *up)
{
    Subtract((VEC3 *)&moby->forward, target, &moby->pos);
    Normalize((VEC3 *)&moby->forward);
    moby->forward.w = 0.0f;
    Cross((VEC3 *)&moby->right, up, (VEC3 *)&moby->forward);
    moby->right.w = 0.0f;
    Normalize((VEC3 *)&moby->right);
    Cross((VEC3 *)&moby->up, (VEC3 *)&moby->forward, (VEC3 *)&moby->right);
    moby->up.w = 0.0f;
}

int Lvl02Train_Init__FP4Moby(Moby *self)
{
    CurveLink *params = self->params;
    TrainState *state = self->state;

    if (!MOBY_InitCurveLink__FP9CurveLink(params))
        return 0;
    InitTransient(&state->link, self);
    AddTransient(&state->link, GetCollisionAttributes(self));
    state->curvePoint = params->point;
    CopyVector(&self->pos, &params->curve->points[state->curvePoint].pos);
    LookAt(self, &params->curve->points[state->curvePoint + 1].pos, &G_UpVector);
    return 1;
}
