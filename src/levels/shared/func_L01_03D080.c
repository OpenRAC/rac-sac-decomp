/* func_L01_03D080 -- 1268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bounces a rolling body off a surface: friction and spin change the speed along
 * the surface, the rest is reflected, and the rotation axis and the turn per step
 * follow from the new motion.
 */

typedef struct VEC3 {
    float x;            /* 0x00 */
    float y;            /* 0x04 */
    float z;            /* 0x08 */
} VEC3;

typedef struct RollingBody {
    char pad_00[4];
    VEC3 velocity;      /* 0x04 */
    VEC3 axis;          /* 0x10 */
    float spinSin;      /* 0x1C */
    float spinCos;      /* 0x20 */
    char pad_24[4];
    VEC3 normal;        /* 0x28 */
} RollingBody;

typedef struct BounceParams {
    char pad_00[8];
    float friction;     /* 0x08 */
    float restitution;  /* 0x0C */
    float spinTransfer; /* 0x10 */
    float spinKeep;     /* 0x14 */
} BounceParams;

extern float sqrtf(float x);
extern float fabsf(float x);
extern float atan2f(float y, float x);
extern float cosf(float x);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

/* out = a - b * s */
static __inline__ void SubScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x - b->x * s;
    out->y = a->y - b->y * s;
    out->z = a->z - b->z * s;
}

/* out = a * s + b * t */
static __inline__ void Combine(VEC3 *out, const VEC3 *a, float s, const VEC3 *b, float t)
{
    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* Scales a vector to unit length; fails when it is too short. */
static __inline__ unsigned char Normalize(VEC3 *out, const VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367432e-07f) {
        return 0;
    }
    scale = 1.0f / sqrtf(len2);
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return 1;
}

/* Limits a value to -limit .. limit without branches. */
static __inline__ float ClampAbs(float value, float limit)
{
    float twice = value - limit + fabsf(value + limit);

    return (twice + 2.0f * limit - fabsf(2.0f * limit - twice)) * 0.25f;
}

static __inline__ void SinCos(float angle, float *s, float *c)
{
    float cosine = cosf(angle);
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    *s = sine;
    *c = cosine;
}

void func_L01_03D080(RollingBody *self, float radius, const BounceParams *params)
{
    VEC3 tangent;
    VEC3 roll;
    VEC3 axis;
    float along = Dot(&self->velocity, &self->normal);

    SubScaled(&tangent, &self->velocity, &self->normal, along);
    Cross(&roll, &self->axis, &self->normal);
    if (Normalize(&roll, &roll)) {
        float spin = atan2f(self->spinSin, self->spinCos) * radius;
        float keep = 1.0f - params->spinTransfer;

        Combine(&tangent, &tangent, keep, &roll, spin * params->spinTransfer);
    }
    Scale(&tangent, &tangent, params->friction);
    SubScaled(&self->velocity, &tangent, &self->normal, along * params->restitution);
    Cross(&axis, &self->normal, &tangent);
    if (Normalize(&self->axis, &axis)) {
        float angle = ClampAbs(params->friction * Length(&tangent) / radius, 2.3561945f);

        SinCos(angle, &self->spinSin, &self->spinCos);
    } else {
        float keep = params->spinKeep;
        float c = self->spinCos * keep + (1.0f - keep);
        float s = self->spinSin * keep;
        float inv = 1.0f / sqrtf(c * c + s * s);

        self->spinCos = c * inv;
        self->spinSin = s * inv;
    }
}
