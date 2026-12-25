/* func_00112350 -- 124 bytes.
 *
 * A function of the boot executable at 0x00112350; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates the first three rows of a 4x4 matrix about the y axis by an angle
 * given as sine and cosine and writes them to a 4x4 matrix. The y values are
 * not copied.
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

void func_00112350(Mat44 *out, Mat44 *in, float s, float c)
{
    float x0 = in->row[0].v.x;
    float z0 = in->row[0].v.z;
    float x1 = in->row[1].v.x;
    float z1 = in->row[1].v.z;
    float x2 = in->row[2].v.x;
    float z2 = in->row[2].v.z;

    out->row[0].v.x = x0 * c + z0 * s;
    out->row[0].v.z = z0 * c - x0 * s;
    out->row[1].v.x = x1 * c + z1 * s;
    out->row[1].v.z = z1 * c - x1 * s;
    out->row[2].v.x = x2 * c + z2 * s;
    out->row[2].v.z = z2 * c - x2 * s;
}
