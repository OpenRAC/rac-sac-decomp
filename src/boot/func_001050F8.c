/* func_001050F8 -- 164 bytes.
 *
 * A function of the boot executable at 0x001050F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies a quaternion by the conjugate of a second quaternion and stores
 * the product.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Quat_MultiplyConjugate__FP4QUATPC4QUATT1.c.
 */

typedef struct {
    float x, y, z, w;
} QUAT;

void func_001050F8(QUAT *out, const QUAT *a, const QUAT *b)
{
    float ax = a->x;
    float ay = a->y;
    float az = a->z;
    float aw = a->w;
    float bx = b->x;
    float by = b->y;
    float bz = b->z;
    float bw = b->w;

    out->x = ((ax * bw - ay * bz) + az * by) - aw * bx;
    out->y = ((ax * bz + ay * bw) - az * bx) - aw * by;
    out->z = ((ay * bx - ax * by) + az * bw) - aw * bz;
    out->w = ((aw * bw + ax * bx) + ay * by) + az * bz;
}
