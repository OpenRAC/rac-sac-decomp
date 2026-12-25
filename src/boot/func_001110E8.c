/* func_001110E8 -- 112 bytes.
 *
 * A function of the boot executable at 0x001110E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies each row of a packed 3x3 matrix by its own factor and writes the
 * result to the upper 3x3 of a 4x4 matrix. The fourth column and the fourth row
 * are not written. The second argument is not read.
 */

typedef struct {
    float m[4][4];
} Mat4;

typedef struct {
    float m[3][3];
} Mat3;

void func_001110E8(Mat4 *out, int unused, Mat3 *in, float x, float y, float z)
{
    float v00 = x * in->m[0][0];
    float v01 = x * in->m[0][1];
    float v02 = x * in->m[0][2];
    float v10 = y * in->m[1][0];
    float v11 = y * in->m[1][1];
    float v12 = y * in->m[1][2];
    float v20 = z * in->m[2][0];
    float v21 = z * in->m[2][1];
    float v22 = z * in->m[2][2];

    out->m[0][0] = v00;
    out->m[0][1] = v01;
    out->m[0][2] = v02;
    out->m[1][0] = v10;
    out->m[1][1] = v11;
    out->m[1][2] = v12;
    out->m[2][0] = v20;
    out->m[2][1] = v21;
    out->m[2][2] = v22;
}
