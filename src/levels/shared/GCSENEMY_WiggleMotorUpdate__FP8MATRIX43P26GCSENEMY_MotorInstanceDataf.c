/* GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf
 * -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the matrix of an object that rocks on two waves. Each wave is
 * turned by its step, and the sum of the two heights times the scale gives
 * the slope of the first two axes; the position is set to zero. A countdown
 * then runs. When it has ended, a spin about the third axis runs from the
 * stored angle to zero with an eased start and end, and after it the next
 * wait and spin are drawn from the preset.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_0FD598.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    Vec3 row[3];
    Vec3 position;
} Transform;

typedef struct {
    char pad00[0x2C];
    float wait_min;
    float wait_max;
} Preset;

typedef struct {
    Vec2 phase;
    Vec2 step;
} Wave;

typedef struct {
    Preset *preset;
    Wave waves[2];
    float wait;
    float spin;
    float spin_step;
    float spin_angle;
} State;

extern float sqrtf(float x);
extern float floorf(float x);
extern float cosf(float x);

extern void GCSENEMY_WiggleMotorBeginSpin__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfigff(State *state, Preset *preset, float wait_min, float wait_max);
extern void LeftMulRotateAxisZInternal__FP4VEC3T0PC4VEC3T2ff(Vec3 *out_a, Vec3 *out_b, Vec3 *a, Vec3 *b, float sine, float cosine);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Rotate(Vec2 *v, const Vec2 *step)
{
    float x = v->x;
    float y = v->y;
    float cosine = step->x;
    float sine = step->y;

    v->x = cosine * x - sine * y;
    v->y = cosine * y + sine * x;
}

static __inline__ float EaseInOut(float t)
{
    float rest;

    if (t < 0.5f)
        return 2.0f * t * t;
    rest = 1.0f - t;
    return 1.0f - 2.0f * rest * rest;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

void GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(Transform *out, State *state, float scale)
{
    Preset *preset = state->preset;
    float slope = 0.0f;
    float length;
    float inverse;
    float wait;
    Wave *wave;

    for (wave = &state->waves[0]; wave != &state->waves[2]; wave++) {
        Rotate(&wave->phase, &wave->step);
        slope += wave->phase.y;
    }
    slope *= scale;
    length = Sqrt(slope * slope + 1.0f);
    inverse = 1.0f / length;
    Set(&out->row[1], slope * inverse, inverse, 0.0f);
    Set(&out->row[0], inverse, -out->row[1].x, 0.0f);
    Set(&out->row[2], 0.0f, 0.0f, 1.0f);
    wait = state->wait - 1.0f;
    if (wait < 0.0f) {
        float spin = state->spin - state->spin_step;

        if (spin < 0.0f) {
            GCSENEMY_WiggleMotorBeginSpin__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfigff(state, preset, preset->wait_min, preset->wait_max);
        } else {
            float angle;
            float cosine;

            state->spin = spin;
            angle = WrapAngle(state->spin_angle * EaseInOut(spin)) * scale;
            cosine = cosf(angle);
            LeftMulRotateAxisZInternal__FP4VEC3T0PC4VEC3T2ff(&out->row[0], &out->row[1], &out->row[0], &out->row[1], SineFromCosine(angle, cosine),
                        cosine);
        }
    } else {
        state->wait = wait;
    }
    Set(&out->position, 0.0f, 0.0f, 0.0f);
}
