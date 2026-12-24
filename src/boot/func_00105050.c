/* func_00105050 -- 164 bytes.
 *
 * A function of the boot executable at 0x00105050; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies two quaternions, a by b, and stores the product.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_122C60.c.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Quat;

void func_00105050(Quat *out, Quat *a, Quat *b)
{
    float aw;
    float bw;
    float ax;
    float bx;
    float by;
    float bz;
    float ay;
    float az;

    ax = a->x;
    az = a->z;
    bx = b->x;
    by = b->y;
    bz = b->z;
    ay = a->y;
    aw = a->w;
    bw = b->w;

    out->x = (aw * bx + ax * bw + ay * bz) - az * by;
    out->y = (aw * by - ax * bz) + ay * bw + az * bx;
    out->z = ((aw * bz + ax * by) - ay * bx) + az * bw;
    out->w = ((aw * bw - ax * bx) - ay * by) - az * bz;
}
