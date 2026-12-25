/* func_00107068 -- 116 bytes.
 *
 * A function of the boot executable at 0x00107068; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds a rotation about the X axis, by an angle in radians, as a 3x3 matrix.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/VEC_ConstructRotZMat3__FP7MATRIX3f.c.
 */

typedef struct {
    float m[9];
} MATRIX3;

extern float func_0017AAA0(float x);   /* sine */
extern float func_0017A9B8(float x);   /* cosine */

void func_00107068(MATRIX3 *out, float angle)
{
    float s = func_0017AAA0(angle);
    float c = func_0017A9B8(angle);

    out->m[0] = 1.0f;
    out->m[1] = 0.0f;
    out->m[2] = 0.0f;
    out->m[3] = 0.0f;
    out->m[4] = c;
    out->m[5] = s;
    out->m[6] = 0.0f;
    out->m[7] = -s;
    out->m[8] = c;
}
