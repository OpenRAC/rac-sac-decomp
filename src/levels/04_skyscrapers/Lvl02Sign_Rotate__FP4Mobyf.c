/* Lvl02Sign_Rotate__FP4Mobyf -- 816 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the sign about its right axis, keeping its scale, and moves its entry in the
 * dynamic grid to its new collision box. The original multiplies the axes by the scale only
 * when the scale is already about 1; otherwise it normalizes the axis of rotation.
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

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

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

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    struct SignState *state;        /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct GridLink {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    Moby *owner;                    /* 0x04 */
} GridLink;

typedef struct SignState {
    GridLink link;                  /* 0x00 */
    char pad_08[0x8];
    float scale;                    /* 0x10 */
} SignState;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

/* A byte-sized truth value, like the C++ bool. */
typedef struct Bool8 {
    unsigned char value;
} Bool8;

extern WorldGrid G_dynaGrid[];

extern float sqrtf(float x);
extern float fabsf(float x);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *output, const MATRIX4 *input, const MATRIX3 *rotation);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Box3 *min, Box3 *max, const Moby *moby);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, GridLink *link,
    const Box3 *min, const Box3 *max, int attributes);

static __inline__ unsigned char NearlyEqual(float a, float b, float eps)
{
    Bool8 equal;

    equal.value = 1;
    if (!(fabsf(a - b) <= eps)) {
        equal.value = 0;
    }
    return equal.value;
}

static __inline__ void Copy3(VEC3 *out, const VEC4 *in)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Normalize(VEC3 *v)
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

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Release(WorldGrid *grid, unsigned short *index)
{
    if (*index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *index);
        *index = 0xFFFF;
    }
}

static __inline__ void RemoveLink(GridLink *link)
{
    Release(&G_dynaGrid[link->grid], &link->index);
}

static __inline__ void MoveLink(GridLink *link, const Box3 *min, const Box3 *max, unsigned int attributes, int grid)
{
    RemoveLink(link);
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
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

/* Moves the object's entry in the dynamic grid to its new collision box. */
static __inline__ void UpdateGrid(const Moby *self, GridLink *link)
{
    Box3 min;
    Box3 max;
    CollisionForm *form;
    unsigned int attributes;
    int solid;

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
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        MoveLink(link, &min, &max, attributes, IsLarge(&min, &max));
    } else {
        RemoveLink(link);
    }
}

void Lvl02Sign_Rotate__FP4Mobyf(Moby *self, float angle)
{
    SignState *state = self->state;
    VEC3 axis;
    MATRIX3 rotation;
    unsigned char unscaled = NearlyEqual(state->scale, 1.0f, 0.00001f);

    Copy3(&axis, &self->matrix.right);
    if (!unscaled) {
        Normalize(&axis);
    }
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &axis, angle);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
    if (unscaled) {
        Scale(&self->matrix.right, state->scale);
        Scale(&self->matrix.up, state->scale);
        Scale(&self->matrix.forward, state->scale);
    }
    UpdateGrid(self, &state->link);
}
