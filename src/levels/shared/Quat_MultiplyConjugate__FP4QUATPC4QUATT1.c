/* Quat_MultiplyConjugate__FP4QUATPC4QUATT1 -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a quaternion by the conjugate of a second quaternion (x, y, z, w
 * order) and stores the product.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Quat;

void Quat_MultiplyConjugate__FP4QUATPC4QUATT1(Quat *out, Quat *a, Quat *b)
{
    float ax;
    float ay;
    float az;
    float aw;
    float bx;
    float by;
    float bz;
    float bw;

    ax = a->x;
    ay = a->y;
    az = a->z;
    aw = a->w;
    bx = b->x;
    by = b->y;
    bz = b->z;
    bw = b->w;

    out->x = ((ax * bw - ay * bz) + az * by) - aw * bx;
    out->y = ((ax * bz + ay * bw) - az * bx) - aw * by;
    out->z = ((ay * bx - ax * by) + az * bw) - aw * bz;
    out->w = ((aw * bw + ax * bx) + ay * by) + az * bz;
}
