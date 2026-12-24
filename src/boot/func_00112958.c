/* func_00112958 -- 124 bytes.
 *
 * A function of the boot executable at 0x00112958; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns two vectors in the plane they span, from the cosine c and the sine s:
 * the first result is s * a + c * b and the second is s * b - c * a.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_13A840.c.
 */

void func_00112958(float *o0, float *o1, const float *a, const float *b, float c, float s)
{
    float ax = a[0], ay = a[1], az = a[2];
    float bx = b[0], by = b[1], bz = b[2];

    o0[0] = s * ax + c * bx;
    o0[1] = s * ay + c * by;
    o0[2] = s * az + c * bz;
    o1[0] = s * bx - c * ax;
    o1[1] = s * by - c * ay;
    o1[2] = s * bz - c * az;
}
