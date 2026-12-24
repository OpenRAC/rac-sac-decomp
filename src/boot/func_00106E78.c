/* func_00106E78 -- 144 bytes.
 *
 * A function of the boot executable at 0x00106E78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds a rotation matrix around the third axis.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_123F10.c.
 */

typedef struct Matrix {
    float m[16];
} Matrix;

extern float func_0017AAA0(float x); /* sine */
extern float func_0017A9B8(float x); /* cosine */

void func_00106E78(Matrix *matrix, float angle)
{
    float sine = func_0017AAA0(angle);
    float cosine = func_0017A9B8(angle);

    matrix->m[0] = cosine;
    matrix->m[1] = sine;
    matrix->m[2] = 0.0f;
    matrix->m[3] = 0.0f;
    matrix->m[4] = -sine;
    matrix->m[5] = cosine;
    matrix->m[6] = 0.0f;
    matrix->m[7] = 0.0f;
    matrix->m[8] = 0.0f;
    matrix->m[9] = 0.0f;
    matrix->m[10] = 1.0f;
    matrix->m[11] = 0.0f;
    matrix->m[12] = 0.0f;
    matrix->m[13] = 0.0f;
    matrix->m[14] = 0.0f;
    matrix->m[15] = 1.0f;
}
