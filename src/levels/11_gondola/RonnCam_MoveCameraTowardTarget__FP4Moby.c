/* RonnCam_MoveCameraTowardTarget__FP4Moby -- 1248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the camera towards the wanted point and turns its axes towards the wanted
 * axes, by a cubic of the distance left, then makes the axes orthonormal again.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 left;                  /* 0x00 */
    VEC4 at;                    /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct RonnCamParams {
    char pad_00[0x10];
    float tension;              /* 0x10 */
} RonnCamParams;

typedef struct RonnCamState {
    char pad_00[0xC];
    MATRIX4 wanted;             /* 0x0C */
    char pad_4C[0xC];
    VEC3 wantedPoint;           /* 0x58 */
    float inverseRange;         /* 0x64 */
} RonnCamState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x14];
    RonnCamParams *params;      /* 0x54 */
    RonnCamState *state;        /* 0x58 */
} Moby;

extern float sqrtf(float x);

static __inline__ float Distance(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

/* Cubic through y1 at 0 and y2 at 1, shaped by the values before and after. */
static __inline__ float CubicInterpolate(float y0, float y1, float y2, float y3, float t)
{
    float t2 = t * t;
    float a0 = y3 - y2 - y0 + y1;
    float a1 = y0 - y1 - a0;
    float a2 = y2 - y0;

    return a0 * t2 * t + a1 * t2 + a2 * t + y1;
}

static __inline__ float EaseCurve(float from, float to, float tension, float t)
{
    return CubicInterpolate(to - tension, from, to, tension + from, t);
}

static __inline__ void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x + (b->x - a->x) * t;
    out->y = a->y + (b->y - a->y) * t;
    out->z = a->z + (b->z - a->z) * t;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Makes the axes orthonormal, keeping the direction of the up axis. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->up);
    Cross(&m->left, &m->at, &m->up);
    m->left.w = 0.0f;
    Normalize(&m->left);
    Cross(&m->at, &m->up, &m->left);
    m->at.w = 0.0f;
}

void RonnCam_MoveCameraTowardTarget__FP4Moby(Moby *self)
{
    RonnCamState *state = self->state;
    RonnCamParams *params = self->params;
    float t = Distance((VEC3 *)&self->matrix.pos, &state->wantedPoint) * state->inverseRange;

    Lerp((VEC3 *)&self->matrix.pos, (VEC3 *)&self->matrix.pos, &state->wantedPoint, EaseCurve(0.0f, 1.0f, params->tension, t));
    Lerp((VEC3 *)&self->matrix.at, (VEC3 *)&self->matrix.at, (VEC3 *)&state->wanted.at, EaseCurve(0.0f, 1.0f, params->tension, t));
    Lerp((VEC3 *)&self->matrix.up, (VEC3 *)&self->matrix.up, (VEC3 *)&state->wanted.up, EaseCurve(0.0f, 1.0f, params->tension, t));
    Lerp((VEC3 *)&self->matrix.left, (VEC3 *)&self->matrix.left, (VEC3 *)&state->wanted.left, EaseCurve(0.0f, 1.0f, params->tension, t));
    Orthonormalize(&self->matrix);
}
