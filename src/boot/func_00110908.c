/* func_00110908 -- 136 bytes.
 *
 * A function of the boot executable at 0x00110908; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves the translation of a 4 by 4 matrix to the point the matrix maps the
 * given coordinates to. The first argument is not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0ECAB0.c.
 */

void func_00110908(void *self, float *m, float x, float y, float z)
{
    float r0, r1, r2;

    r0 = x * m[0];
    r1 = x * m[1];
    r2 = x * m[2];
    r0 = r0 + y * m[4];
    r1 = r1 + y * m[5];
    r2 = r2 + y * m[6];
    r0 = r0 + z * m[8];
    r1 = r1 + z * m[9];
    r2 = r2 + z * m[10];
    r0 = r0 + m[12];
    r1 = r1 + m[13];
    r2 = r2 + m[14];
    m[12] = r0;
    m[13] = r1;
    m[14] = r2;
}
