/* func_001122D0 -- 124 bytes.
 *
 * A function of the boot executable at 0x001122D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates the first three rows of a 3x3 matrix about the y axis by an angle
 * given as sine and cosine and writes them to a 3x3 matrix. The y values are
 * not copied.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 row[3];
} Mat33;

void func_001122D0(Mat33 *out, Mat33 *in, float s, float c)
{
    float x0 = in->row[0].x;
    float z0 = in->row[0].z;
    float x1 = in->row[1].x;
    float z1 = in->row[1].z;
    float x2 = in->row[2].x;
    float z2 = in->row[2].z;

    out->row[0].x = x0 * c + z0 * s;
    out->row[0].z = z0 * c - x0 * s;
    out->row[1].x = x1 * c + z1 * s;
    out->row[1].z = z1 * c - x1 * s;
    out->row[2].x = x2 * c + z2 * s;
    out->row[2].z = z2 * c - x2 * s;
}
