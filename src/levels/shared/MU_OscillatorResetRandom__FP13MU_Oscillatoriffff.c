/* MU_OscillatorResetRandom__FP13MU_Oscillatoriffff -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a row of oscillators at random phases and gives each a random step
 * angle between the two limits, turning either way, at a random size.
 * The last random number of an oscillator also sets the phase of the next.
 */

#define PI 3.14159274f
#define RAND_TO_UNIT 4.65661287e-10f
#define RAND_TO_ANGLE 2.92583624e-09f

typedef struct MU_OscillatorVector {
    float c;
    float s;
} MU_OscillatorVector;

typedef struct MU_Oscillator {
    MU_OscillatorVector value; /* 0x00 */
    MU_OscillatorVector step;  /* 0x08 */
} MU_Oscillator;

extern int rand(void);
extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);

void MU_OscillatorResetRandom__FP13MU_Oscillatoriffff(
    MU_Oscillator *osc, int count,
    float minStep, float maxStep,
    float minAmplitude, float maxAmplitude)
{
    float stepScale = (maxStep - minStep) * RAND_TO_UNIT;
    float amplitudeScale = (maxAmplitude - minAmplitude) * RAND_TO_UNIT;
    float phaseRand = (float)rand();

    if (count <= 0)
        return;
    do {
        float stepRand = (float)rand();
        float signRand = (float)rand();
        float amplitudeRand = (float)rand();
        float phase = phaseRand * RAND_TO_ANGLE + -PI;
        float turn = minStep + stepScale * stepRand;
        float amplitude;
        float angle;
        float c;
        float s;
        float stepC;
        float stepS;

        angle = turn * (1.0f - 2.0f * floorf(signRand * RAND_TO_UNIT + 0.5f));
        amplitude = minAmplitude + amplitudeScale * amplitudeRand;
        phaseRand = amplitudeRand;
        c = cosf(phase);
        s = sqrtf(1.0f - c * c);
        if (phase < 0.0f)
            s = -s;
        stepC = cosf(angle);
        stepS = sqrtf(1.0f - stepC * stepC);
        if (angle < 0.0f)
            stepS = -stepS;
        osc->step.s = stepS;
        osc->step.c = stepC;
        osc->value.c = c * amplitude;
        osc->value.s = s * amplitude;
        osc++;
    } while (--count != 0);
}
