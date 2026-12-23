/* Reflect__17ProjectileContentP4MobyPC4VEC3N22 -- 656 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a projectile into the direction reflected by a surface and moves it one
 * unit along; a projectile left without a direction is vaporized.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

struct ProjectileContent;

typedef struct ProjectileContentVtbl {
    char pad_00[0x10];
    short vaporizeDelta;            /* 0x10 */
    short vaporizeIndex;            /* 0x12 */
    void (*vaporize)(void *self, Moby *moby);   /* 0x14 */
} ProjectileContentVtbl;

typedef struct ProjectileContent {
    int field_00;                   /* 0x00 */
    const ProjectileContentVtbl *vtbl;  /* 0x04 */
} ProjectileContent;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern void VEC_Reflect__FP4VEC3PC4VEC3T1(VEC3 *out, const VEC3 *direction, const VEC3 *normal);

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Normalizes a vector unless it is too short, and tells whether it could. */
static __inline__ unsigned char TryNormalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return 0;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
    return 1;
}

/* Builds the other axes of a matrix from its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void Reflect__17ProjectileContentP4MobyPC4VEC3N22(ProjectileContent *self, Moby *moby,
                                                  const VEC3 *normal, const VEC3 *arg3,
                                                  const VEC3 *arg4)
{
    VEC3 *direction = (VEC3 *)&moby->matrix.forward;

    VEC_Reflect__FP4VEC3PC4VEC3T1(direction, direction, normal);
    if (TryNormalize(&moby->matrix.forward)) {
        BuildBasis(&moby->matrix, (const VEC4 *)&G_UpVector);
        Add(&moby->matrix.pos, &moby->matrix.pos, &moby->matrix.forward);
    } else {
        self->vtbl->vaporize((char *)self + self->vtbl->vaporizeDelta, moby);
    }
}
