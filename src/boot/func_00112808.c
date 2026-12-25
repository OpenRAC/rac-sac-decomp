/* func_00112808 -- 164 bytes.
 *
 * A function of the boot executable at 0x00112808; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates every row of a four-row matrix of three floats a row about the z
 * axis by an angle given as sine and cosine and writes the result to a
 * four-row matrix of three floats a row. The first three rows go through the
 * shared helper, the translation row is rotated here.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 row[4];
} Mat43;

extern void func_00112680(Vec3 *o0, Vec3 *o1, Vec3 *o2, Vec3 *i0, Vec3 *i1, Vec3 *i2, float s, float c);

void func_00112808(Mat43 *out, Mat43 *in, float s, float c)
{
    float x;
    float y;
    float z0;
    float z1;
    float z2;
    float z3;

    func_00112680(&out->row[0], &out->row[1], &out->row[2],
                  &in->row[0], &in->row[1], &in->row[2], s, c);
    z0 = in->row[0].z;
    z1 = in->row[1].z;
    z2 = in->row[2].z;
    x = in->row[3].x;
    y = in->row[3].y;
    z3 = in->row[3].z;
    out->row[0].z = z0;
    out->row[1].z = z1;
    out->row[2].z = z2;
    out->row[3].x = x * c - y * s;
    out->row[3].y = x * s + y * c;
    out->row[3].z = z3;
}
