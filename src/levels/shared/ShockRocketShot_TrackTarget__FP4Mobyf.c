/* ShockRocketShot_TrackTarget__FP4Mobyf -- 1260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a shock rocket toward its target by at most the turn rate of its
 * level, drops a target that is dying or behind it, and derives the flight
 * direction from the new orientation.
 *
 * As in the original code, the position is set to the origin and then overwritten
 * with the saved one before it is read, and the two tests for a target behind the
 * rocket each drop it in a branch of their own.
 */

#define PI 3.14159274f

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct ShockRocketShotState {
    char pad_00[0x18];
    struct Moby *target;  /* 0x18 */
    VEC3 direction;       /* 0x1C */
    float field_28;       /* 0x28 */
    float pitch;          /* 0x2C */
    float yaw;            /* 0x30 */
    unsigned short level; /* 0x34 */
} ShockRocketShotState;

typedef struct Moby {
    VEC4 row[3];                 /* 0x00 */
    VEC4 pos;                    /* 0x30 */
    char pad_40[0x58 - 0x40];
    ShockRocketShotState *state; /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;          /* 0x64 */
} Moby;

extern const float D_L03_002D8478[]; /* turn rate per weapon level */
extern const VEC3 D_L03_002D2D68;    /* forward axis */

extern float atan2f(float y, float x);
extern float sqrtf(float x);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff(void *matrix, float yaw, float pitch);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *matrix, const VEC3 *v);

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Set4(VEC4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void SubPos(VEC3 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367432e-07f)) {
        float length = sqrtf(lengthSq);

        Scale(v, v, 1.0f / length);
    }
}

/* Brings an angle back into [-pi, pi]. */
#define WRAP_ANGLE(angle) \
    { \
        if ((angle) > PI) { \
            (angle) -= 2.0f * PI; \
        } \
        if ((angle) < -PI) { \
            (angle) += 2.0f * PI; \
        } \
    }

static __inline__ const float *Clamp(const float *value, const float *lo, const float *hi)
{
    if (*value < *lo) {
        return lo;
    }
    return *hi < *value ? hi : value;
}

void ShockRocketShot_TrackTarget__FP4Mobyf(Moby *self, float dt)
{
    ShockRocketShotState *state = self->state;
    VEC4 pos;
    VEC3 dir;
    float angle;

    Copy4(&pos, &self->pos);
    if (state->target != 0 && (state->target->flags & 6)) {
        state->target = 0;
    }
    if (state->target != 0) {
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(state->target, &dir, 0, 0);
        SubPos(&dir, &dir, &self->pos);
        angle = atan2f(dir.x, dir.z) - state->yaw;
        WRAP_ANGLE(angle)
        if (angle > 0.5f * PI) {
            state->target = 0;
        } else if (angle < -0.5f * PI) {
            state->target = 0;
        } else {
            float rate = D_L03_002D8478[state->level];
            float yawMin = -rate;
            float pitchMin;

            angle = *Clamp(&angle, &yawMin, &rate);
            state->yaw += angle;
            WRAP_ANGLE(state->yaw)
            angle = atan2f(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z)) - state->pitch;
            WRAP_ANGLE(angle)
            pitchMin = -rate;
            angle = *Clamp(&angle, &pitchMin, &rate);
            state->pitch += angle;
            WRAP_ANGLE(state->pitch)
            VEC_MakeMat3x4FromYawPitch__FP7MATRIX4ff(self, state->yaw, state->pitch);
            Set4(&self->pos, 0.0f, 0.0f, 0.0f, 1.0f);
            Copy4(&self->pos, &pos);
        }
    }
    dir = D_L03_002D2D68;
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&state->direction, self, &dir);
    Normalize(&state->direction);
}
