/* func_001124E0 -- 144 bytes.
 *
 * A function of the boot executable at 0x001124E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates every row of a four-row matrix of three floats a row about the y
 * axis by an angle given as sine and cosine and writes the result to a
 * four-row matrix of three floats a row. The first three rows go through the
 * shared helper, the translation row is rotated here.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 row[3];
} Mat33;

typedef struct {
    Vec3 row[4];
} Mat43;

extern void func_001122D0(Mat33 *out, Mat33 *in, float s, float c);

void func_001124E0(Mat43 *out, Mat43 *in, float s, float c)
{
    float x;
    float z;
    float y0;
    float y1;
    float y2;
    float y3;

    func_001122D0((Mat33 *)out, (Mat33 *)in, s, c);
    y0 = in->row[0].y;
    y1 = in->row[1].y;
    y2 = in->row[2].y;
    x = in->row[3].x;
    y3 = in->row[3].y;
    z = in->row[3].z;
    out->row[0].y = y0;
    out->row[1].y = y1;
    out->row[2].y = y2;
    out->row[3].y = y3;
    out->row[3].x = x * c + z * s;
    out->row[3].z = z * c - x * s;
}
