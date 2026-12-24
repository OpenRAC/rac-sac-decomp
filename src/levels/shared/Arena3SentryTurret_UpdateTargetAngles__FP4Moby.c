/* Arena3SentryTurret_UpdateTargetAngles__FP4Moby -- 772 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the angles that point the turret at its current target, measured from its rest
 * pose. The missiles and the poison clouds are always fired straight up.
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

typedef struct TurretState {
    char pad_00[8];
    MATRIX4 restMatrix;             /* 0x08 */
    char pad_48[4];
    int projectileType;             /* 0x4C */
    char pad_50[8];
    float targetPitch;              /* 0x58 */
    float targetYaw;                /* 0x5C */
    struct Moby *target;            /* 0x60 */
    VEC3 targets[3];                /* 0x64 */
    char pad_88[0x7C];
    unsigned int targetIndex;       /* 0x104 */
} TurretState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    TurretState *state;             /* 0x58 */
} Moby;

#define AIM_OFFSET (-1.0f)          /* the turret aims a little below the target */

extern float sqrtf(float x);
extern double acos(double x);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float CrossY(const VEC3 *a, const VEC3 *b)
{
    return a->z * b->x - a->x * b->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

/* Normalizes a vector and returns its length; takes the fallback when it is too short. */
static __inline__ float NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (len2 < 9.5367431640625e-7f) {
        Copy(out, fallback);
        return 0.0f;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
    return len;
}

void Arena3SentryTurret_UpdateTargetAngles__FP4Moby(Moby *self)
{
    TurretState *state = self->state;
    VEC3 flat;
    VEC3 rise;
    float distance;
    float flatDot;
    float riseDot;
    int left;
    double angle;

    if (state->projectileType == 1 || state->projectileType == 3) {
        state->targetYaw = 0.0f;
        state->targetPitch = 1.57079637f;
        return;
    }
    Sub(&flat, &state->targets[state->targetIndex], (const VEC3 *)&self->matrix.row[3]);
    rise.y = flat.y + AIM_OFFSET;
    flat.y = state->restMatrix.row[2].y;
    distance = NormalizeOr(&flat, &flat, (const VEC3 *)&self->matrix.row[2]);
    Set(&rise, state->restMatrix.row[2].x * distance, rise.y, state->restMatrix.row[2].z * distance);
    NormalizeOr(&rise, &rise, (const VEC3 *)&self->matrix.row[2]);

    left = CrossY(&flat, (const VEC3 *)&state->restMatrix.row[2]) > 0.0f ? 0 : 1;
    flatDot = Dot(&flat, (const VEC3 *)&state->restMatrix.row[2]);
    riseDot = Dot(&rise, (const VEC3 *)&state->restMatrix.row[2]);
    angle = acos(flatDot);
    if (!left)
        angle *= -1.0;
    state->targetYaw = angle;
    state->targetPitch = acos(riseDot) * -1.0;
}
