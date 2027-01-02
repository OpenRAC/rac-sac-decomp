/* Reflect__25SentryTurret02ShotContentP4MobyPC4VEC3N22 -- 860 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sends the shot back the way it came with a little random spread, rebuilds
 * its orientation around the new direction and restarts its flight.
 *
 * The retail code clears the w of the right row twice, after the cross product
 * and again with the other rows.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 forward; /* 0x10 */
    VEC4 up;      /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct ShotState {
    float time; /* 0x00 */
} ShotState;

typedef struct Moby {
    MATRIX4 matrix;   /* 0x00 */
    char pad_40[0x18];
    ShotState *state; /* 0x58 */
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

static __inline__ void AddScaled(VEC4 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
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

static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *up)
{
    Copy(&m->up, up);
    Cross(&m->right, &m->forward, &m->up);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->forward, &m->up, &m->right);
    m->right.w = 0.0f;
    m->forward.w = 0.0f;
    m->up.w = 0.0f;
    m->pos.w = 1.0f;
}

void Reflect__25SentryTurret02ShotContentP4MobyPC4VEC3N22(void *self, Moby *moby, const VEC3 *position,
                                                         const VEC3 *normal, const VEC3 *direction)
{
    ShotState *state = moby->state;
    VEC4 up;
    VEC3 spread;
    float angle;

    up.w = 0.0f;
    Negate(&up, &moby->matrix.up);
    angle = RandomRange(-PI * 0.5f, PI * 0.5f);
    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&spread, (VEC3 *)&moby->matrix.up, (VEC3 *)&moby->matrix.forward, angle);
    up.x += spread.x * 0.1f;
    up.y += spread.y * 0.1f;
    up.z += spread.z * 0.1f;
    Normalize(&up);
    BuildBasis(&moby->matrix, &up);
    AddScaled(&moby->matrix.pos, &moby->matrix.up, 10.0f * (1.0f / 25.0f));
    state->time = 0.0f;
}
