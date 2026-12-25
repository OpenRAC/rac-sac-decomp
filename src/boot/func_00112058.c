/* func_00112058 -- 164 bytes.
 *
 * A function of the boot executable at 0x00112058; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates the four rows of a 4x4 matrix around the x axis by an angle given as
 * sine and cosine. The called function writes the y and z values of the first
 * three rows; the x values and the translation row are done here. The fourth
 * column is not written. The third argument is not read.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Row;

void func_00111F78(Vec3 *o0, Vec3 *o1, Vec3 *o2, Vec3 *i0, Vec3 *i1, Vec3 *i2, float s, float c);

void func_00112058(Row *out, Row *in, int unused, float s, float c)
{
    float x0;
    float x1;
    float x2;
    float x3;
    float y3;
    float z3;

    func_00111F78(&out[0].v, &out[1].v, &out[2].v, &in[0].v, &in[1].v, &in[2].v, s, c);
    x0 = in[0].v.x;
    x1 = in[1].v.x;
    x2 = in[2].v.x;
    x3 = in[3].v.x;
    y3 = in[3].v.y;
    z3 = in[3].v.z;
    out[0].v.x = x0;
    out[1].v.x = x1;
    out[2].v.x = x2;
    out[3].v.x = x3;
    out[3].v.y = y3 * c - z3 * s;
    out[3].v.z = y3 * s + z3 * c;
}
