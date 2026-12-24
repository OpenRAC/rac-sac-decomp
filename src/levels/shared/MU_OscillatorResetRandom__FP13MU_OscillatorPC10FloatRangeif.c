/* MU_OscillatorResetRandom__FP13MU_OscillatorPC10FloatRangeif -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives each oscillator of an array a random phase, the given amplitude and a
 * random angular speed from its own range, turning in a random direction.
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

extern int rand(void);
extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);

void MU_OscillatorResetRandom__FP13MU_OscillatorPC10FloatRangeif(
    MU_Oscillator *osc, const FloatRange *speed, int count, float amplitude)
{
    float phase = (float)rand();

    if (count > 0) {
        do {
            float pick = (float)rand();
            float next = (float)rand();
            float rate = speed->min + (speed->max - speed->min) * 4.65661287e-10f * pick;
            float angle = phase * 2.92583624e-09f + -3.14159274f;
            float step;
            float c;
            float s;
            float stepC;
            float stepS;

            step = rate * (1.0f - 2.0f * floorf(next * 4.65661287e-10f + 0.5f));
            phase = next;
            c = cosf(angle);
            s = sqrtf(1.0f - c * c);
            if (angle < 0.0f)
                s = -s;
            stepC = cosf(step);
            stepS = sqrtf(1.0f - stepC * stepC);
            if (step < 0.0f)
                stepS = -stepS;
            osc->step.y = stepS;
            osc->step.x = stepC;
            osc->value.x = c * amplitude;
            osc->value.y = s * amplitude;
            osc++;
            speed++;
        } while (--count != 0);
    }
}
