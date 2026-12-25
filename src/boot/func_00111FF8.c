/* func_00111FF8 -- 92 bytes.
 *
 * A function of the boot executable at 0x00111FF8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates the three rows of a packed 3x3 matrix around the x axis by an angle
 * given as sine and cosine. The called function writes the y and z values; the x
 * values are copied here. The third argument is not read.
 */

typedef struct {
    float x, y, z;
} Vec3;

void func_00111F78(Vec3 *o0, Vec3 *o1, Vec3 *o2, Vec3 *i0, Vec3 *i1, Vec3 *i2, float s, float c);

void func_00111FF8(Vec3 *out, Vec3 *in, int unused, float s, float c)
{
    float x0;
    float x1;
    float x2;

    func_00111F78(&out[0], &out[1], &out[2], &in[0], &in[1], &in[2], s, c);
    x0 = in[0].x;
    x1 = in[1].x;
    x2 = in[2].x;
    out[0].x = x0;
    out[1].x = x1;
    out[2].x = x2;
}
