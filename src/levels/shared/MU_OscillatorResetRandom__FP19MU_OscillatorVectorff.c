/* MU_OscillatorResetRandom__FP19MU_OscillatorVectorff -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random direction and scales it by a random length between the two
 * float arguments.
 * Adapted from rac5-sm-decomp src/levels/03_kalidon/LEVEL_03_120130.c.
 */

typedef struct {
    float x;
    float y;
} MU_OscillatorVector;

extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);

void MU_OscillatorResetRandom__FP19MU_OscillatorVectorff(MU_OscillatorVector *self, float lo, float hi)
{
    float turn = (float)rand();
    float size = (float)rand();
    float angle = turn * (3.1415927f / 1073741824.0f) + -3.1415927f;
    float length = lo + (hi - lo) * (size * (1.0f / 2147483648.0f));
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    self->x = c * length;
    self->y = s * length;
}
