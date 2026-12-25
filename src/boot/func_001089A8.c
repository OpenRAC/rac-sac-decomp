/* func_001089A8 -- 932 bytes.
 *
 * A function of the boot executable at 0x001089A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies two 4 by 4 matrices. The product goes through a temporary matrix,
 * so the output may be either input; the compiled code also stores the
 * temporary, although it is not read from memory again.
 */

typedef struct {
    float m[16];
} MATRIX4;

void func_001089A8(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b)
{
    float t[16];

    t[0] = a->m[0] * b->m[0] + a->m[1] * b->m[4] + a->m[2] * b->m[8] + a->m[3] * b->m[12];
    t[1] = a->m[0] * b->m[1] + a->m[1] * b->m[5] + a->m[2] * b->m[9] + a->m[3] * b->m[13];
    t[2] = a->m[0] * b->m[2] + a->m[1] * b->m[6] + a->m[2] * b->m[10] + a->m[3] * b->m[14];
    t[3] = a->m[0] * b->m[3] + a->m[1] * b->m[7] + a->m[2] * b->m[11] + a->m[3] * b->m[15];
    t[4] = a->m[4] * b->m[0] + a->m[5] * b->m[4] + a->m[6] * b->m[8] + a->m[7] * b->m[12];
    t[5] = a->m[4] * b->m[1] + a->m[5] * b->m[5] + a->m[6] * b->m[9] + a->m[7] * b->m[13];
    t[6] = a->m[4] * b->m[2] + a->m[5] * b->m[6] + a->m[6] * b->m[10] + a->m[7] * b->m[14];
    t[7] = a->m[4] * b->m[3] + a->m[5] * b->m[7] + a->m[6] * b->m[11] + a->m[7] * b->m[15];
    t[8] = a->m[8] * b->m[0] + a->m[9] * b->m[4] + a->m[10] * b->m[8] + a->m[11] * b->m[12];
    t[9] = a->m[8] * b->m[1] + a->m[9] * b->m[5] + a->m[10] * b->m[9] + a->m[11] * b->m[13];
    t[10] = a->m[8] * b->m[2] + a->m[9] * b->m[6] + a->m[10] * b->m[10] + a->m[11] * b->m[14];
    t[11] = a->m[8] * b->m[3] + a->m[9] * b->m[7] + a->m[10] * b->m[11] + a->m[11] * b->m[15];
    t[12] = a->m[12] * b->m[0] + a->m[13] * b->m[4] + a->m[14] * b->m[8] + a->m[15] * b->m[12];
    t[13] = a->m[12] * b->m[1] + a->m[13] * b->m[5] + a->m[14] * b->m[9] + a->m[15] * b->m[13];
    t[14] = a->m[12] * b->m[2] + a->m[13] * b->m[6] + a->m[14] * b->m[10] + a->m[15] * b->m[14];
    t[15] = a->m[12] * b->m[3] + a->m[13] * b->m[7] + a->m[14] * b->m[11] + a->m[15] * b->m[15];

    out->m[0] = t[0];
    out->m[1] = t[1];
    out->m[2] = t[2];
    out->m[3] = t[3];
    out->m[4] = t[4];
    out->m[5] = t[5];
    out->m[6] = t[6];
    out->m[7] = t[7];
    out->m[8] = t[8];
    out->m[9] = t[9];
    out->m[10] = t[10];
    out->m[11] = t[11];
    out->m[12] = t[12];
    out->m[13] = t[13];
    out->m[14] = t[14];
    out->m[15] = t[15];
}
