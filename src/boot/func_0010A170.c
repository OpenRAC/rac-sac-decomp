/* func_0010A170 -- 252 bytes.
 *
 * A function of the boot executable at 0x0010A170; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies a vector of four floats by a 4 by 4 matrix. The result is built
 * in a local and then copied, so the output may be the input vector.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_126100.c.
 */

typedef struct {
    float f[4];
} Vec4;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    float v[4];
} Vector;

void func_0010A170(Vec4 *dst, Matrix *mat, Vector *vec)
{
    Vec4 out;

    out.f[0] = vec->v[0] * mat->m[0] + vec->v[1] * mat->m[4]
             + vec->v[2] * mat->m[8] + vec->v[3] * mat->m[12];
    out.f[1] = vec->v[0] * mat->m[1] + vec->v[1] * mat->m[5]
             + vec->v[2] * mat->m[9] + vec->v[3] * mat->m[13];
    out.f[2] = vec->v[0] * mat->m[2] + vec->v[1] * mat->m[6]
             + vec->v[2] * mat->m[10] + vec->v[3] * mat->m[14];
    out.f[3] = vec->v[0] * mat->m[3] + vec->v[1] * mat->m[7]
             + vec->v[2] * mat->m[11] + vec->v[3] * mat->m[15];
    *dst = out;
}
