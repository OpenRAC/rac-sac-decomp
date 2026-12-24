/* func_00110AF0 -- 136 bytes.
 *
 * A function of the boot executable at 0x00110AF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves the translation of a packed matrix of four rows of three floats, in
 * place, by an offset given in the axes of the matrix. The first argument is
 * not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0ECAB0.c.
 */

void func_00110AF0(void *unused, float *m, float x, float y, float z)
{
    float r0, r1, r2;

    r0 = x * m[0];
    r1 = x * m[1];
    r2 = x * m[2];
    r0 = r0 + y * m[3];
    r1 = r1 + y * m[4];
    r2 = r2 + y * m[5];
    r0 = r0 + z * m[6];
    r1 = r1 + z * m[7];
    r2 = r2 + z * m[8];
    r0 = r0 + m[9];
    r1 = r1 + m[10];
    r2 = r2 + m[11];
    m[9] = r0;
    m[10] = r1;
    m[11] = r2;
}
