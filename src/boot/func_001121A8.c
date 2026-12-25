/* func_001121A8 -- 164 bytes.
 *
 * A function of the boot executable at 0x001121A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates every row of a 4x4 matrix about the x axis by an angle given as
 * sine and cosine and writes the result to a four-row matrix of three floats
 * a row. The first three rows go through the shared helper, the translation
 * row is rotated here. The fourth column is dropped.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Row4;

typedef struct {
    Vec3 row[4];
} Mat43;

typedef struct {
    Row4 row[4];
} Mat44;

extern void func_00111F78(Vec3 *o0, Vec3 *o1, Vec3 *o2, Vec3 *i0, Vec3 *i1, Vec3 *i2, float s, float c);

void func_001121A8(Mat43 *out, Mat44 *in, float s, float c)
{
    float y;
    float z;
    float x0;
    float x1;
    float x2;
    float x3;

    func_00111F78(&out->row[0], &out->row[1], &out->row[2],
                  &in->row[0].v, &in->row[1].v, &in->row[2].v, s, c);
    x0 = in->row[0].v.x;
    x1 = in->row[1].v.x;
    x2 = in->row[2].v.x;
    x3 = in->row[3].v.x;
    y = in->row[3].v.y;
    z = in->row[3].v.z;
    out->row[0].x = x0;
    out->row[1].x = x1;
    out->row[2].x = x2;
    out->row[3].x = x3;
    out->row[3].y = y * c - z * s;
    out->row[3].z = y * s + z * c;
}
