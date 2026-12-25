/* func_0012D870 -- 1076 bytes.
 *
 * Rebuilds an 8 by 8 block of pixels. It multiplies the coefficients by the
 * scale table of the given quantizer, runs the inverse cosine transform over
 * the columns and then the rows in fixed point, adds the rounded result to
 * the predicted pixels and writes the block with the given line stride.
 * Columns with only a constant term take a short path.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/FastmIDCT8x8WithMotion.c.
 */

extern const int D_001FF440[][64];

#define SCALE(value, factor) (((value) * (factor)) >> 11)

void func_0012D870(unsigned char *output, int stride, const short *input,
                            int quantizer, const unsigned char *prediction)
{
    int v0, v1, v2, v3, v4, v5, v6, v7;
    int m0, m1, m2, m3;
    int rotated, d25, s07, d07, s25;
    const int *scale;
    int *work;
    unsigned char *row;
    const unsigned char *base;
    int count;
    int block[64];

    base = prediction;
    scale = D_001FF440[quantizer];
    work = block;
    for (count = 8; count > 0; count--) {
        if ((input[8] | input[16] | input[24] | input[32] | input[40] | input[48] | input[56]) == 0) {
            int flat = SCALE(input[0], scale[0]);

            work[0] = flat;
            work[8] = flat;
            work[16] = flat;
            work[24] = flat;
            work[32] = flat;
            work[40] = flat;
            work[48] = flat;
            work[56] = flat;
            input++;
            scale++;
            work++;
            continue;
        }

        v0 = SCALE(input[0], scale[0]);
        v1 = SCALE(input[16], scale[16]);
        v2 = SCALE(input[32], scale[32]);
        v3 = SCALE(input[48], scale[48]);
        m0 = v0 + v2;
        m1 = v0 - v2;
        m3 = v1 + v3;
        m2 = SCALE(v1 - v3, 2896) - m3;
        v0 = m0 + m3;
        v3 = m0 - m3;
        v1 = m1 + m2;
        v2 = m1 - m2;

        v4 = SCALE(input[8], scale[8]);
        v5 = SCALE(input[24], scale[24]);
        v6 = SCALE(input[40], scale[40]);
        v7 = SCALE(input[56], scale[56]);
        s25 = v6 + v5;
        d25 = v6 - v5;
        s07 = v4 + v7;
        d07 = v4 - v7;
        v7 = s07 + s25;
        m1 = SCALE(s07 - s25, 2896);
        rotated = SCALE(d25 + d07, 3784);
        m0 = SCALE(d07, 2217) - rotated;
        m2 = SCALE(d25, -5352) + rotated;
        v6 = m2 - v7;
        v5 = m1 - v6;
        v4 = m0 + v5;

        work[0] = v0 + v7;
        work[56] = v0 - v7;
        work[8] = v1 + v6;
        work[48] = v1 - v6;
        work[16] = v2 + v5;
        work[40] = v2 - v5;
        work[32] = v3 + v4;
        work[24] = v3 - v4;
        input++;
        scale++;
        work++;
    }

    work = block;
    row = output;
    for (count = 7; count >= 0; count--) {
        m0 = work[0] + work[4];
        m1 = work[0] - work[4];
        m3 = work[2] + work[6];
        m2 = SCALE(work[2] - work[6], 2896) - m3;
        v0 = m0 + m3;
        v3 = m0 - m3;
        v1 = m1 + m2;
        v2 = m1 - m2;

        s25 = work[5] + work[3];
        d25 = work[5] - work[3];
        s07 = work[1] + work[7];
        d07 = work[1] - work[7];
        v7 = s07 + s25;
        m1 = SCALE(s07 - s25, 2896);
        rotated = SCALE(d25 + d07, 3784);
        m0 = SCALE(d07, 2217) - rotated;
        m2 = SCALE(d25, -5352) + rotated;
        v6 = m2 - v7;
        v5 = m1 - v6;
        v4 = m0 + v5;

        row[0] = base[0] + ((v0 + v7 + 127) >> 8);
        row[7] = base[7] + ((v0 - v7 + 127) >> 8);
        row[1] = base[1] + ((v1 + v6 + 127) >> 8);
        row[6] = base[6] + ((v1 - v6 + 127) >> 8);
        row[2] = base[2] + ((v2 + v5 + 127) >> 8);
        row[5] = base[5] + ((v2 - v5 + 127) >> 8);
        row[4] = base[4] + ((v3 + v4 + 127) >> 8);
        row[3] = base[3] + ((v3 - v4 + 127) >> 8);
        row += stride;
        base += 8;
        work += 8;
    }
}
