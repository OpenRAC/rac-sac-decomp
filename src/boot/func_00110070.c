/* func_00110070 -- 512 bytes.
 *
 * A function of the boot executable at 0x00110070; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies the four rows of a 4x4 matrix by a packed 3x3 matrix. The fourth
 * column of the output is set to 0, 0, 0 and 1. All inputs are read before the
 * first write, so input and output may be the same matrix.
 */

typedef struct {
    float m[4][4];
} Mat4;

typedef struct {
    float m[3][3];
} Mat3;

void func_00110070(Mat4 *out, Mat4 *a, Mat3 *b)
{
    float a00, a01, a02, a10, a11, a12, a20, a21, a22, a30, a31, a32;
    float b00, b01, b02, b10, b11, b12, b20, b21, b22;

    a00 = a->m[0][0];
    a01 = a->m[0][1];
    a02 = a->m[0][2];
    a10 = a->m[1][0];
    a11 = a->m[1][1];
    a12 = a->m[1][2];
    a20 = a->m[2][0];
    a21 = a->m[2][1];
    a22 = a->m[2][2];
    a30 = a->m[3][0];
    a31 = a->m[3][1];
    a32 = a->m[3][2];
    b00 = b->m[0][0];
    b01 = b->m[0][1];
    b02 = b->m[0][2];
    b10 = b->m[1][0];
    b11 = b->m[1][1];
    b12 = b->m[1][2];
    b20 = b->m[2][0];
    b21 = b->m[2][1];
    b22 = b->m[2][2];
    out->m[0][0] = a00 * b00 + a01 * b10 + a02 * b20;
    out->m[0][1] = a00 * b01 + a01 * b11 + a02 * b21;
    out->m[0][2] = a00 * b02 + a01 * b12 + a02 * b22;
    out->m[0][3] = 0.0f;
    out->m[1][0] = a10 * b00 + a11 * b10 + a12 * b20;
    out->m[1][1] = a10 * b01 + a11 * b11 + a12 * b21;
    out->m[1][2] = a10 * b02 + a11 * b12 + a12 * b22;
    out->m[1][3] = 0.0f;
    out->m[2][0] = a20 * b00 + a21 * b10 + a22 * b20;
    out->m[2][1] = a20 * b01 + a21 * b11 + a22 * b21;
    out->m[2][2] = a20 * b02 + a21 * b12 + a22 * b22;
    out->m[2][3] = 0.0f;
    out->m[3][0] = a30 * b00 + a31 * b10 + a32 * b20;
    out->m[3][1] = a30 * b01 + a31 * b11 + a32 * b21;
    out->m[3][2] = a30 * b02 + a31 * b12 + a32 * b22;
    out->m[3][3] = 1.0f;
}
