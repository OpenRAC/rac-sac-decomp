/* func_0010A2D0 -- 88 bytes.
 *
 * A function of the boot executable at 0x0010A2D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes the transpose of the upper 3 by 3 part of a 4 by 4 matrix to a 3 by 3
 * matrix.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_126218.c.
 */

typedef struct { float m[3][3]; } Matrix3;
typedef struct { float m[4][4]; } Matrix4;

void func_0010A2D0(Matrix3 *dst, Matrix4 *src)
{
    int i;
    int j;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            dst->m[i][j] = src->m[j][i];
}
