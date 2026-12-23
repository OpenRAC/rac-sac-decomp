/* GCSENEMY_BankMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf
 * -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances a sway of three axes and builds its transform. Each axis is a
 * damped spring around a rest value. The offsets, scaled by a gain and the
 * time, tilt a forward vector that is normalized, and a roll angle from its x
 * part tilts the up hint. The result is an orthonormal basis with a zero
 * position.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_0FDCB8.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float gain;
    float rollScale;
    float stiffness;
    float damping;
} SwaySettings;

typedef struct {
    SwaySettings *settings;
    float offset[3];
    float velocity[3];
    float rest[3];
} Sway;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Transform;

extern float asinf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *hint);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Orient(Transform *transform, Vec3 *forward, Vec3 *hint)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(&transform->right, &transform->up, forward, hint);
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline float Length(const Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    return Sqrt(square);
}

static inline void Scale(Vec3 *out, const Vec3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static inline void Normalize(Vec3 *out, const Vec3 *in)
{
    float length = Length(in);
    float inverse = 1.0f / length;

    Scale(out, in, inverse);
}

void GCSENEMY_BankMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(Transform *transform, Sway *sway, float time)
{
    SwaySettings *settings = sway->settings;
    float stiffness = settings->stiffness;
    float damping = settings->damping;
    float gain;
    float angle;
    float cosine;
    float sine;
    Vec3 direction;
    Vec3 forward;
    Vec3 hint;
    int i;

    for (i = 0; i < 3; i++) {
        float *offset = &sway->offset[i];
        float rest = sway->rest[i];
        float distance = *offset - rest;
        float speed = (sway->velocity[i] + distance * stiffness) * damping;
        float target = speed + distance * damping;

        *offset = target + rest;
        sway->velocity[i] = speed - target * stiffness;
    }
    gain = settings->gain * time;
    Set(&direction, gain * sway->offset[0], gain * sway->offset[1], gain * sway->offset[2] + 1.0f);
    Normalize(&forward, &direction);
    angle = settings->rollScale * asinf(forward.x);
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    hint.x = sine;
    hint.y = cosine;
    hint.z = 0.0f;
    Orient(transform, &forward, &hint);
    Copy(&transform->forward, &forward);
    Set(&transform->position, 0.0f, 0.0f, 0.0f);
}
