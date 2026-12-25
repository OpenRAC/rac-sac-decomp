/* func_00105358 -- 60 bytes.
 *
 * A function of the boot executable at 0x00105358; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes the rotation of a quaternion into a 4 by 4 matrix. The position row
 * is kept and the fourth column gets the values of the identity matrix.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Quat_ConvertToMatrixSavePos__FP7MATRIX4PC4QUAT.c.
 */

typedef struct {
    float x, y, z, w;
} QUAT;

typedef struct {
    float m[4][4];
} MATRIX4;

extern void func_00105E78(MATRIX4 *m, const QUAT *q);

void func_00105358(MATRIX4 *m, const QUAT *q)
{
    func_00105E78(m, q);
    m->m[0][3] = 0.0f;
    m->m[1][3] = 0.0f;
    m->m[2][3] = 0.0f;
    m->m[3][3] = 1.0f;
}
