/* func_001053E8 -- 52 bytes.
 *
 * A function of the boot executable at 0x001053E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a quaternion to a matrix of three rotation rows and a position row,
 * three floats each, and clears the position.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0E8910.c.
 */

typedef struct {
    float x, y, z, w;
} QUAT;

typedef struct {
    float rows[3][3];
    float x; /* 0x24 */
    float y; /* 0x28 */
    float z; /* 0x2C */
} MATRIX43;

extern void func_00105F30(MATRIX43 *m, const QUAT *q);

void func_001053E8(MATRIX43 *m, const QUAT *q)
{
    func_00105F30(m, q);
    m->x = m->y = m->z = 0.0f;
}
