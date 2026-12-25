/* func_00112450 -- 144 bytes.
 *
 * A function of the boot executable at 0x00112450; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates every row of a 4x4 matrix about the y axis by an angle given as
 * sine and cosine and writes the result to a 4x4 matrix. The first three rows
 * go through the shared helper, the translation row is rotated here. The
 * fourth column is left alone.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Row4;

typedef struct {
    Row4 row[4];
} Mat44;

extern void func_00112350(Mat44 *out, Mat44 *in, float s, float c);

void func_00112450(Mat44 *out, Mat44 *in, float s, float c)
{
    float x;
    float z;
    float y0;
    float y1;
    float y2;
    float y3;

    func_00112350(out, in, s, c);
    y0 = in->row[0].v.y;
    y1 = in->row[1].v.y;
    y2 = in->row[2].v.y;
    x = in->row[3].v.x;
    y3 = in->row[3].v.y;
    z = in->row[3].v.z;
    out->row[0].v.y = y0;
    out->row[1].v.y = y1;
    out->row[2].v.y = y2;
    out->row[3].v.y = y3;
    out->row[3].v.x = x * c + z * s;
    out->row[3].v.z = z * c - x * s;
}
