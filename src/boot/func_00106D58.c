/* func_00106D58 -- 144 bytes.
 *
 * A function of the boot executable at 0x00106D58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds the 4 by 4 matrix of a rotation about the x axis.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_123DF0.c.
 */

typedef struct {
    float m[16];
} Matrix;

extern float func_0017AAA0(float x);   /* sinf */
extern float func_0017A9B8(float x);   /* cosf */

void func_00106D58(Matrix *matrix, float angle)
{
    float sine = func_0017AAA0(angle);
    float cosine = func_0017A9B8(angle);

    matrix->m[0] = 1.0f;
    matrix->m[1] = 0.0f;
    matrix->m[2] = 0.0f;
    matrix->m[3] = 0.0f;
    matrix->m[4] = 0.0f;
    matrix->m[5] = cosine;
    matrix->m[6] = sine;
    matrix->m[7] = 0.0f;
    matrix->m[8] = 0.0f;
    matrix->m[9] = -sine;
    matrix->m[10] = cosine;
    matrix->m[11] = 0.0f;
    matrix->m[12] = 0.0f;
    matrix->m[13] = 0.0f;
    matrix->m[14] = 0.0f;
    matrix->m[15] = 1.0f;
}
