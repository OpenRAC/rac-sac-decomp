/* VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4PC8MATRIX43 -- 716 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a full 4x4 matrix by a 4x3 transform whose last column is implied.
 * Every element is read before the first one is written, so the result may
 * be one of the operands.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4PC8MATRIX43(MATRIX4 *out, const MATRIX4 *a, const MATRIX43 *b)
{
    float a00 = a->m[0][0], a01 = a->m[0][1], a02 = a->m[0][2], a03 = a->m[0][3];
    float a10 = a->m[1][0], a11 = a->m[1][1], a12 = a->m[1][2], a13 = a->m[1][3];
    float a20 = a->m[2][0], a21 = a->m[2][1], a22 = a->m[2][2], a23 = a->m[2][3];
    float a30 = a->m[3][0], a31 = a->m[3][1], a32 = a->m[3][2], a33 = a->m[3][3];
    float b00 = b->m[0][0], b01 = b->m[0][1], b02 = b->m[0][2];
    float b10 = b->m[1][0], b11 = b->m[1][1], b12 = b->m[1][2];
    float b20 = b->m[2][0], b21 = b->m[2][1], b22 = b->m[2][2];
    float b30 = b->m[3][0], b31 = b->m[3][1], b32 = b->m[3][2];

    out->m[0][0] = a00 * b00 + a01 * b10 + a02 * b20 + a03 * b30;
    out->m[0][1] = a00 * b01 + a01 * b11 + a02 * b21 + a03 * b31;
    out->m[0][2] = a00 * b02 + a01 * b12 + a02 * b22 + a03 * b32;
    out->m[0][3] = a03;
    out->m[1][0] = a10 * b00 + a11 * b10 + a12 * b20 + a13 * b30;
    out->m[1][1] = a10 * b01 + a11 * b11 + a12 * b21 + a13 * b31;
    out->m[1][2] = a10 * b02 + a11 * b12 + a12 * b22 + a13 * b32;
    out->m[1][3] = a13;
    out->m[2][0] = a20 * b00 + a21 * b10 + a22 * b20 + a23 * b30;
    out->m[2][1] = a20 * b01 + a21 * b11 + a22 * b21 + a23 * b31;
    out->m[2][2] = a20 * b02 + a21 * b12 + a22 * b22 + a23 * b32;
    out->m[2][3] = a23;
    out->m[3][0] = a30 * b00 + a31 * b10 + a32 * b20 + a33 * b30;
    out->m[3][1] = a30 * b01 + a31 * b11 + a32 * b21 + a33 * b31;
    out->m[3][2] = a30 * b02 + a31 * b12 + a32 * b22 + a33 * b32;
    out->m[3][3] = a33;
}
