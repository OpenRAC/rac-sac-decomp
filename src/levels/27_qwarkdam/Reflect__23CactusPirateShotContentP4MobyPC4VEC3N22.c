/* Reflect__23CactusPirateShotContentP4MobyPC4VEC3N22 -- 616 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the shot back the way it came with a little random spread and rebuilds
 * its orientation around the new direction.
 *
 * The retail code clears the w of the right row twice, after the cross product
 * and again with the other rows.
 *
 * Adapted from rac-sac-decomp
 * src/levels/27_qwarkdam/Reflect__26CactusPirateBigShotContentP4MobyPC4VEC3N22.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;   /* 0x00 */
} Moby;

extern int rand(void);
extern float sqrtf(float x);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);

#define PI 3.14159274f
#define RAND_SCALE (1.0f / 2147483648.0f)

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * RAND_SCALE * range + low;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.53674316e-07f)) {
        float length = sqrtf(lengthSq);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward)
{
    Copy(&m->forward, forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

void Reflect__23CactusPirateShotContentP4MobyPC4VEC3N22(void *self, Moby *moby, const VEC3 *position,
                                                         const VEC3 *normal, const VEC3 *direction)
{
    VEC4 forward;
    VEC3 spread;
    float angle;

    forward.w = 0.0f;
    Negate(&forward, &moby->matrix.forward);
    angle = RandomRange(0.0f, PI * 2.0f);
    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&spread, (VEC3 *)&moby->matrix.up, (VEC3 *)&moby->matrix.forward, angle);
    forward.x += spread.x * 0.1f;
    forward.y += spread.y * 0.1f;
    forward.z += spread.z * 0.1f;
    BuildBasis(&moby->matrix, &forward);
}
