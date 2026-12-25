/* MU_OscillatorResetRandom__FP19MU_OscillatorVectorT0iff -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a row of oscillators at random phases and gives each a random step
 * angle between the two limits, turning either way.
 * The last random number of an oscillator also sets the phase of the next.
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

static __inline__ float MapRand(float value, float scale, float offset)
{
    return value * scale + offset;
}

void MU_OscillatorResetRandom__FP19MU_OscillatorVectorT0iff(
    MU_OscillatorVector *value, MU_OscillatorVector *step, int count,
    float minStep, float maxStep)
{
    float stepScale = (maxStep - minStep) * RAND_TO_UNIT;
    float phaseRand = (float)rand();
    int i;

    for (i = 0; i < count; i++) {
        float stepRand = (float)rand();
        float signRand = (float)rand();
        float phase = MapRand(phaseRand, RAND_TO_ANGLE, -PI);
        float turn = minStep + stepScale * stepRand;
        float side = MapRand(signRand, RAND_TO_UNIT, 0.5f);
        MU_OscillatorVector *v = &value[i];
        MU_OscillatorVector *d = &step[i];
        float angle;
        float c;
        float s;

        phaseRand = signRand;
        angle = turn * (1.0f - 2.0f * floorf(side));
        c = cosf(phase);
        s = sqrtf(1.0f - c * c);
        if (phase < 0.0f)
            s = -s;
        v->c = c;
        v->s = s;
        c = cosf(angle);
        s = sqrtf(1.0f - c * c);
        if (angle < 0.0f)
            s = -s;
        d->s = s;
        d->c = c;
    }
}
