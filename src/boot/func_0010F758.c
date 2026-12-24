/* func_0010F758 -- 568 bytes.
 *
 * A function of the boot executable at 0x0010F758; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies two affine matrices, output = first * second. The first has rows
 * of four floats, the second is packed as twelve floats, a 3x3 part and a
 * translation row. The output has rows of four floats, with the fourth column
 * set to 0, 0, 0 and 1. All inputs are read before the first write, so input
 * and output may be the same matrix.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_128338.c.
 */

typedef struct {
    float m[4][4];
} Mat4;

typedef struct {
    float r[3][3];
    float t[3];
} Mat34;

void func_0010F758(Mat4 *o, Mat4 *a, Mat34 *b)
{
    float a00, a01, a02, a10, a11, a12, a20, a21, a22, a30, a31, a32;
    float b00, b01, b02, b10, b11, b12, b20, b21, b22, t0, t1, t2;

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
    b00 = b->r[0][0];
    b01 = b->r[0][1];
    b02 = b->r[0][2];
    b10 = b->r[1][0];
    b11 = b->r[1][1];
    b12 = b->r[1][2];
    b20 = b->r[2][0];
    b21 = b->r[2][1];
    b22 = b->r[2][2];
    t0 = b->t[0];
    t1 = b->t[1];
    t2 = b->t[2];
    o->m[0][0] = a00 * b00 + a01 * b10 + a02 * b20;
    o->m[0][1] = a00 * b01 + a01 * b11 + a02 * b21;
    o->m[0][2] = a00 * b02 + a01 * b12 + a02 * b22;
    o->m[0][3] = 0.0f;
    o->m[1][0] = a10 * b00 + a11 * b10 + a12 * b20;
    o->m[1][1] = a10 * b01 + a11 * b11 + a12 * b21;
    o->m[1][2] = a10 * b02 + a11 * b12 + a12 * b22;
    o->m[1][3] = 0.0f;
    o->m[2][0] = a20 * b00 + a21 * b10 + a22 * b20;
    o->m[2][1] = a20 * b01 + a21 * b11 + a22 * b21;
    o->m[2][2] = a20 * b02 + a21 * b12 + a22 * b22;
    o->m[2][3] = 0.0f;
    o->m[3][0] = a30 * b00 + a31 * b10 + a32 * b20 + t0;
    o->m[3][1] = a30 * b01 + a31 * b11 + a32 * b21 + t1;
    o->m[3][2] = a30 * b02 + a31 * b12 + a32 * b22 + t2;
    o->m[3][3] = 1.0f;
}
