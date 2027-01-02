/* SecurityLaserRotating_GetCollisionPoint__FP4MobyP4VEC3PC4VEC3f -- 656 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Predicts where the rotating laser meets a target: turns the beam back by the time
 * the shot needs to reach the point and refines the estimate three times.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Predictor_Update__FP9PredictorPC4VEC3PC20PredictorConstraints.c.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SecurityLaserRotatingState {
    char pad_00[0x118];
    VEC3 center; /* 0x118 */
} SecurityLaserRotatingState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x1C];
    SecurityLaserRotatingState *state; /* 0x58 */
} Moby;

extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern float floorf(float x);
extern float cosf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Normalize2(VEC2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = Sqrt(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

static __inline__ float Length2(const VEC2 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y);
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

/* Finds the sine that belongs to a known cosine. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

void SecurityLaserRotating_GetCollisionPoint__FP4MobyP4VEC3PC4VEC3f(Moby *self, VEC3 *out, const VEC3 *source, float speed)
{
    SecurityLaserRotatingState *state = self->state;
    VEC2 arm;
    VEC2 path;
    float radius;
    float baseAngle;
    float time;
    int i;

    arm.x = self->pos.x - state->center.x;
    arm.y = self->pos.z - state->center.z;
    radius = Normalize2(&arm);
    baseAngle = atan2f(arm.y, arm.x);
    time = 0.0f;
    out->y = self->pos.y;
    for (i = 0; i < 3; i++) {
        float angle = WrapAngle(baseAngle - time * (20.0f * 3.14159274f / 180.0f * (1.0f / 25.0f)));
        float c = cosf(angle);
        float s = SinFromCos(angle, c);

        out->x = state->center.x + c * radius;
        out->z = state->center.z + s * radius;
        path.x = out->x - source->x;
        path.y = out->z - source->z;
        time = Length2(&path) / speed;
    }
}
