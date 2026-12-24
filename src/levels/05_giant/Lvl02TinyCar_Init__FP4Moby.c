/* Lvl02TinyCar_Init__FP4Moby -- 964 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links the car to its curve, adds it to the dynamic grid and stands it upright on its
 * starting point, facing the next one; returns 0 when there is no curve.
 *
 * Adapted from rac-sac-decomp src/levels/04_skyscrapers/Lvl02SignSupport_Init__FP4Moby.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct CollisionForm {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    char pad_18[0x1C];
} CollisionForm;

typedef struct MobyType {
    char pad_00[0x4];
    CollisionForm *forms;           /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Box3 {
    float x, y, z, w;
} Box3;

typedef struct Curve {
    char pad_00[0x4];
    VEC4 *points;                   /* 0x04 */
} Curve;

typedef struct CurveLink {
    Curve *curve;                   /* 0x00 */
} CurveLink;

typedef struct TinyCarParams {
    CurveLink link;                 /* 0x00 */
    unsigned char startPoint;       /* 0x04 */
} TinyCarParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    TinyCarParams *params;          /* 0x54 */
    struct TinyCarState *state;     /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next; /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    Moby *owner;                    /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct TinyCarState {
    WorldGridTransientLink link;    /* 0x00 */
    unsigned char point;            /* 0x18 */
} TinyCarState;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Box3 *min, Box3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid,
    WorldGridTransientLink *link, const Box3 *min, const Box3 *max, int attributes);

static __inline__ void InitLink(WorldGridTransientLink *link, Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ void AddLink(WorldGridTransientLink *link, const Box3 *min, const Box3 *max,
    unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ int IsLarge(const Box3 *min, const Box3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.53674316e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    m->forward = *forward;
    m->forward.w = 0.0f;
    Cross(&m->right, up, forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Stands a matrix upright on a point of a curve, facing the next one. */
static __inline__ void PlaceOnCurve(MATRIX4 *m, const CurveLink *link, const unsigned char *point, const VEC3 *up)
{
    Copy3(&m->pos, &link->curve->points[*point]);
    Subtract(&m->forward, &link->curve->points[*point + 1], &m->pos);
    Normalize(&m->forward);
    BuildBasis(m, &m->forward, up);
}

int Lvl02TinyCar_Init__FP4Moby(Moby *self)
{
    TinyCarParams *params = self->params;
    TinyCarState *state = self->state;
    Box3 min;
    Box3 max;
    CollisionForm *form;
    unsigned int attributes;
    int solid;

    if (!MOBY_InitCurveLink__FP9CurveLink(&params->link)) {
        return 0;
    }
    InitLink(&state->link, self);
    form = &self->type->forms[self->form];
    attributes = (self->flags & 0x1420) | 1;
    if (form->unk_0C != 0) {
        attributes |= 0x80;
    }
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (self->type->category == 1) {
        attributes |= 0x800;
    }
    solid = (self->flags >> 3) & 1;
    if (solid != 0) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, self)) {
        AddLink(&state->link, &min, &max, attributes, IsLarge(&min, &max));
    }
    state->point = params->startPoint;
    PlaceOnCurve(&self->matrix, &params->link, &state->point, &G_UpVector);
    return 1;
}
