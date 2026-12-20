/* MatrixMulAssign__FP7MATRIX417MatrixOpScaleEnumfff -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales the three basis columns of a 4x4 matrix by three factors.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0ECB58.c.
 */

void MatrixMulAssign__FP7MATRIX417MatrixOpScaleEnumfff(float *m, int mode, float sx, float sy, float sz)
{
    m[0] = m[0] * sx;
    m[1] = m[1] * sy;
    m[2] = m[2] * sz;
    m[4] = m[4] * sx;
    m[5] = m[5] * sy;
    m[6] = m[6] * sz;
    m[8] = m[8] * sx;
    m[9] = m[9] * sy;
    m[10] = m[10] * sz;
    m[12] = m[12] * sx;
    m[13] = m[13] * sy;
    m[14] = m[14] * sz;
}
