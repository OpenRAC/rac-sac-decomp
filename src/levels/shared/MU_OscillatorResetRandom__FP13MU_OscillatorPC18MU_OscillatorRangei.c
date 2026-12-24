/* MU_OscillatorResetRandom__FP13MU_OscillatorPC18MU_OscillatorRangei -- 568 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives each oscillator of an array a random phase, and a random angular speed
 * and amplitude from its own ranges, turning in a random direction.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct MU_Oscillator {
    VEC2 value; /* 0x0, cosine and sine of the phase, times the amplitude */
    VEC2 step;  /* 0x8, cosine and sine of the angle added per update */
} MU_Oscillator;

typedef struct FloatRange {
    float min;
    float max;
} FloatRange;

typedef struct MU_OscillatorRange {
    FloatRange speed;     /* 0x0 */
    FloatRange amplitude; /* 0x8 */
} MU_OscillatorRange;

extern int rand(void);
extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float Scale(float x, float scale)
{
    return scale * x;
}

void MU_OscillatorResetRandom__FP13MU_OscillatorPC18MU_OscillatorRangei(
    MU_Oscillator *osc, const MU_OscillatorRange *range, int count)
{
    float phase = (float)rand();
    int i;

    for (i = 0; i < count; i++) {
        float pick = (float)rand();
        float side = (float)rand();
        float next = (float)rand();
        float rate = range[i].speed.min
            + (range[i].speed.max - range[i].speed.min) * 4.65661287e-10f * pick;
        float one = 1.0f;
        float angle = Scale(phase, 2.92583624e-09f) + -3.14159274f;
        float minAmplitude = range[i].amplitude.min;
        float amplitudeScale = (range[i].amplitude.max - minAmplitude) * 4.65661287e-10f;
        float amplitude;
        float step;
        float c;
        float s;
        float stepC;
        float stepS;

        step = rate * (one - 2.0f * floorf(side * 4.65661287e-10f + 0.5f));
        amplitude = minAmplitude + amplitudeScale * next;
        phase = next;
        c = cosf(angle);
        s = sqrtf(one - c * c);
        if (angle < 0.0f)
            s = -s;
        stepC = cosf(step);
        stepS = sqrtf(one - stepC * stepC);
        if (step < 0.0f)
            stepS = -stepS;
        osc[i].step.y = stepS;
        osc[i].step.x = stepC;
        osc[i].value.x = c * amplitude;
        osc[i].value.y = s * amplitude;
    }
}
