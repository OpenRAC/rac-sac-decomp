/* func_001072F0 -- 132 bytes.
 *
 * A function of the boot executable at 0x001072F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Transposes a 4 by 4 matrix. Every element is read before the first one is
 * written, so the output may be the input. The source named below permutes
 * sixteen values in another order.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EBA218.c.
 */
typedef struct {
    float m[16];
} MATRIX4;

void func_001072F0(MATRIX4 *out, const MATRIX4 *in)
{
    float m0 = in->m[0];
    float m1 = in->m[1];
    float m2 = in->m[2];
    float m3 = in->m[3];
    float m4 = in->m[4];
    float m5 = in->m[5];
    float m6 = in->m[6];
    float m7 = in->m[7];
    float m8 = in->m[8];
    float m9 = in->m[9];
    float m10 = in->m[10];
    float m11 = in->m[11];
    float m12 = in->m[12];
    float m13 = in->m[13];
    float m14 = in->m[14];
    float m15 = in->m[15];

    out->m[0] = m0;
    out->m[1] = m4;
    out->m[2] = m8;
    out->m[3] = m12;
    out->m[4] = m1;
    out->m[5] = m5;
    out->m[6] = m9;
    out->m[7] = m13;
    out->m[8] = m2;
    out->m[9] = m6;
    out->m[10] = m10;
    out->m[11] = m14;
    out->m[12] = m3;
    out->m[13] = m7;
    out->m[14] = m11;
    out->m[15] = m15;
}
