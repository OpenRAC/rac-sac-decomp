/* MU_OscillatorResetRandom__FP13MU_Oscillatoriff -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives each oscillator of an array a random phase and a random angular speed
 * between two limits, turning in a random direction.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct MU_Oscillator {
    VEC2 value; /* 0x0, cosine and sine of the phase, times the amplitude */
    VEC2 step;  /* 0x8, cosine and sine of the angle added per update */
} MU_Oscillator;

extern int rand(void);
extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);

void MU_OscillatorResetRandom__FP13MU_Oscillatoriff(
    MU_Oscillator *osc, int count, float minSpeed, float maxSpeed)
{
    float scale = (maxSpeed - minSpeed) * 4.65661287e-10f;
    float phase = (float)rand();
    int i;

    for (i = 0; i < count; i++) {
        float pick = (float)rand();
        float next = (float)rand();
        float angle = phase * 2.92583624e-09f + -3.14159274f;
        float rate = minSpeed + scale * pick;
        float side;
        float step;
        float c;
        float s;

        side = floorf(next * 4.65661287e-10f + 0.5f);
        step = rate * (1.0f - 2.0f * side);
        phase = next;
        c = cosf(angle);
        s = sqrtf(1.0f - c * c);
        if (angle < 0.0f)
            s = -s;
        osc->value.x = c;
        osc->value.y = s;
        c = cosf(step);
        s = sqrtf(1.0f - c * c);
        if (step < 0.0f)
            s = -s;
        osc->step.y = s;
        osc->step.x = c;
        osc++;
    }
}
