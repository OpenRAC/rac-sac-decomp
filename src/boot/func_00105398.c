/* func_00105398 -- 76 bytes.
 *
 * A function of the boot executable at 0x00105398; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a quaternion to a 4 by 4 matrix: func_00105E78 fills in the
 * rotation, the other elements get the values of the identity matrix.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT.c.
 */

typedef struct { float m[16]; } MATRIX4;
typedef struct { float x, y, z, w; } QUAT;

extern void func_00105E78(MATRIX4 *m, const QUAT *q);

void func_00105398(MATRIX4 *m, const QUAT *q) {
    func_00105E78(m, q);
    {
        float zero = 0.0f;
        float one = 1.0f;

        m->m[15] = one;
        m->m[14] = zero;
        m->m[13] = zero;
        m->m[12] = zero;
        m->m[11] = zero;
        m->m[7] = zero;
        m->m[3] = zero;
    }
}
