/* func_00112250 -- 124 bytes.
 *
 * A function of the boot executable at 0x00112250; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates a pair of vectors in their common plane by an angle given as sine
 * and cosine. With c and s for the two factors, the first output is
 * c * a + s * b and the second is c * b - s * a. All inputs are read before
 * the first write.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_13A840.c.
 */

void func_00112250(float *o0, float *o1, const float *a, const float *b, float s, float c)
{
    float ax = a[0], ay = a[1], az = a[2];
    float bx = b[0], by = b[1], bz = b[2];

    o0[0] = c * ax + s * bx;
    o0[1] = c * ay + s * by;
    o0[2] = c * az + s * bz;
    o1[0] = c * bx - s * ax;
    o1[1] = c * by - s * ay;
    o1[2] = c * bz - s * az;
}
