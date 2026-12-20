/* GCSENEMY_RollMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the rolling-motor rotation for a given roll amount: the angle is the
 * roll times the motor's scale factor, and the 4x3 matrix is a 2D rotation
 * about the Z axis with a unit third row.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0FD340.c.
 */
typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct Mat { Vec3 r[4]; } Mat;

extern float cosf(float);
extern float sqrtf(float);

static __inline__ void SetV3(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void GCSENEMY_RollMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(Mat *m, float *k, float a)
{
    float t = a * k[0];
    float c = cosf(t);
    float s = sqrtf(1.0f - c * c);
    if (t < 0.0f)
        s = -s;
    SetV3(&m->r[0], c, s, 0.0f);
    SetV3(&m->r[1], -s, c, 0.0f);
    SetV3(&m->r[2], 0.0f, 0.0f, 1.0f);
    SetV3(&m->r[3], 0.0f, 0.0f, 0.0f);
}
