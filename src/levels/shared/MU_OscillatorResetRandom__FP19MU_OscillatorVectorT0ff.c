/* MU_OscillatorResetRandom__FP19MU_OscillatorVectorT0ff -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an oscillator at a random phase and gives it a random step angle
 * between the two limits, turning either way.
 */

#define PI 3.14159274f
#define RAND_TO_UNIT 4.65661287e-10f
#define RAND_TO_ANGLE 2.92583624e-09f

typedef struct MU_OscillatorVector {
    float c;
    float s;
} MU_OscillatorVector;

extern int rand(void);
extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);

void MU_OscillatorResetRandom__FP19MU_OscillatorVectorT0ff(
    MU_OscillatorVector *value, MU_OscillatorVector *step,
    float minStep, float maxStep)
{
    float phaseRand = (float)rand();
    float stepRand = (float)rand();
    float signRand = (float)rand();
    float phase = phaseRand * RAND_TO_ANGLE + -PI;
    float angle = minStep + (maxStep - minStep) * (stepRand * RAND_TO_UNIT);
    float c;
    float s;

    angle *= 1.0f - 2.0f * floorf(signRand * RAND_TO_UNIT + 0.5f);
    c = cosf(phase);
    s = sqrtf(1.0f - c * c);
    if (phase < 0.0f)
        s = -s;
    value->c = c;
    value->s = s;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    step->c = c;
    step->s = s;
}
