/* MU_OscillatorResetRandom__FP19MU_OscillatorVectoriff -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the oscillator vectors with random phases: each one gets the cosine and
 * the sine of a random angle, scaled by a random size between low and high.
 * Adapted from rac-sac-decomp src/levels/shared/MU_OscillatorResetRandom__FP19MU_OscillatorVectorif.c.
 */

typedef struct MU_OscillatorVector {
    float c;
    float s;
} MU_OscillatorVector;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

void MU_OscillatorResetRandom__FP19MU_OscillatorVectoriff(MU_OscillatorVector *v, int n, float low, float high)
{
    float scale = (high - low) * 4.65661287e-10f;
    float random = rand();

    if (n <= 0)
        return;
    do {
        float next = rand();
        float angle = random * 2.92583624e-09f + -3.14159274f;
        float size = low + scale * next;
        float c;
        float s;

        random = next;
        c = cosf(angle);
        s = sqrtf(1.0f - c * c);
        if (angle < 0.0f)
            s = -s;
        v->c = c * size;
        v->s = s * size;
        v++;
    } while (--n != 0);
}
