/* GCSLANCER_StrafeStateExit__FPv -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Integrates the lancer's strafe velocity into its position (scaled by the
 * step at +0x44), rebuilds its pose matrix from the rotation quaternion and
 * the new position, rescales its axes and negates the step.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10C8B0.c.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Xf {
    float rot[3][3];
    Vec3 pos;
} Xf;

extern void Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(float *m, float *q);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(float *out, float *a, float *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int flag, float *v, float m0, float m1, float m2);

static __inline__ void AddScaled3(float *dst, float *a, float k)
{
    dst[0] = dst[0] + a[0] * k;
    dst[1] = dst[1] + a[1] * k;
    dst[2] = dst[2] + a[2] * k;
}

static __inline__ void Add3(float *out, float *a, float *b)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

void GCSLANCER_StrafeStateExit__FPv(char *o)
{
    Xf xf;

    AddScaled3((float *)(o + 0x1F0), (float *)(o + 0x38), *(float *)(o + 0x44));
    Add3((float *)(o + 0xB8), (float *)(o + 0x1F0), (float *)(o + 0xC));
    Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT((float *)&xf, (float *)(o + 0xA8));
    xf.pos = *(Vec3 *)(o + 0xB8);
    MatrixMul__FP8MATRIX43PC8MATRIX43T1((float *)(o + 0x78), (float *)(o + 0x48), (float *)&xf);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, (float *)(o + 0x78), *(float *)(o + 0x20C), *(float *)(o + 0x20C), *(float *)(o + 0x20C));
    *(float *)(o + 0x44) = -*(float *)(o + 0x44);
}
