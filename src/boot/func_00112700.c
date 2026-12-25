/* func_00112700 -- 92 bytes.
 *
 * A function of the boot executable at 0x00112700; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates every row of a 3x3 matrix about the z axis by an angle given as
 * sine and cosine and writes the result to a 3x3 matrix.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 row[3];
} Mat33;

extern void func_00112680(Vec3 *o0, Vec3 *o1, Vec3 *o2, Vec3 *i0, Vec3 *i1, Vec3 *i2, float s, float c);

void func_00112700(Mat33 *out, Mat33 *in, float s, float c)
{
    float z0;
    float z1;
    float z2;

    func_00112680(&out->row[0], &out->row[1], &out->row[2],
                  &in->row[0], &in->row[1], &in->row[2], s, c);
    z0 = in->row[0].z;
    z1 = in->row[1].z;
    z2 = in->row[2].z;
    out->row[0].z = z0;
    out->row[1].z = z1;
    out->row[2].z = z2;
}
