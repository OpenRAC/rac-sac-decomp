/* func_0012D088 -- 940 bytes.
 *
 * Transforms one 8 by 8 block of 16-bit coefficients back into picture
 * samples. Each coefficient is multiplied by its entry in the scale table,
 * the columns are transformed first with a short cut for columns that only
 * have their first coefficient, then the rows. The results are rounded,
 * shifted down by eight bits and written as bytes to eight rows that lie one
 * pitch apart.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB4E08.c.
 */

#define SCALE(value, factor) (((value) * (factor)) >> 11)

void func_0012D088(unsigned char *output, int pitch, const void *input, const int *scale)
{
    int v0, v1, v2, v3, v4, v5, v6, v7;
    int sum, difference, side, turned;
    int rotation, w10, w11, w12, w13;
    int *work;
    const short *coefficients;
    unsigned char *row;
    int i;
    int block[64];

    coefficients = input;
    work = block;
    for (i = 8; i > 0; i--) {
        if ((coefficients[8] | coefficients[16] | coefficients[24] | coefficients[32]
             | coefficients[40] | coefficients[48] | coefficients[56]) == 0) {
            int level = SCALE(coefficients[0], scale[0]);

            work[0] = level;
            work[8] = level;
            work[16] = level;
            work[24] = level;
            work[32] = level;
            work[40] = level;
            work[48] = level;
            work[56] = level;
            coefficients++;
            scale++;
            work++;
            continue;
        }
        v0 = SCALE(coefficients[0], scale[0]);
        v1 = SCALE(coefficients[16], scale[16]);
        v2 = SCALE(coefficients[32], scale[32]);
        v3 = SCALE(coefficients[48], scale[48]);
        sum = v0 + v2;
        difference = v0 - v2;
        side = v1 + v3;
        turned = SCALE(v1 - v3, 2896) - side;
        v0 = sum + side;
        v3 = sum - side;
        v1 = difference + turned;
        v2 = difference - turned;
        v4 = SCALE(coefficients[8], scale[8]);
        v5 = SCALE(coefficients[24], scale[24]);
        v6 = SCALE(coefficients[40], scale[40]);
        v7 = SCALE(coefficients[56], scale[56]);
        w13 = v6 + v5;
        w10 = v6 - v5;
        w11 = v4 + v7;
        w12 = v4 - v7;
        v7 = w11 + w13;
        difference = SCALE(w11 - w13, 2896);
        rotation = SCALE(w10 + w12, 3784);
        sum = SCALE(w12, 2217) - rotation;
        turned = SCALE(w10, -5352) + rotation;
        v6 = turned - v7;
        v5 = difference - v6;
        v4 = sum + v5;
        work[0] = v0 + v7;
        work[56] = v0 - v7;
        work[8] = v1 + v6;
        work[48] = v1 - v6;
        work[16] = v2 + v5;
        work[40] = v2 - v5;
        work[32] = v3 + v4;
        work[24] = v3 - v4;
        coefficients++;
        scale++;
        work++;
    }

    work = block;
    row = output;
    for (i = 0; i < 8; i++) {
        sum = work[0] + work[4];
        difference = work[0] - work[4];
        side = work[2] + work[6];
        turned = SCALE(work[2] - work[6], 2896) - side;
        v0 = sum + side;
        v3 = sum - side;
        v1 = difference + turned;
        v2 = difference - turned;
        w13 = work[5] + work[3];
        w10 = work[5] - work[3];
        w11 = work[1] + work[7];
        w12 = work[1] - work[7];
        v7 = w11 + w13;
        difference = SCALE(w11 - w13, 2896);
        rotation = SCALE(w10 + w12, 3784);
        sum = SCALE(w12, 2217) - rotation;
        turned = SCALE(w10, -5352) + rotation;
        v6 = turned - v7;
        v5 = difference - v6;
        v4 = sum + v5;
        row[0] = (v0 + v7 + 127) >> 8;
        row[7] = (v0 - v7 + 127) >> 8;
        row[1] = (v1 + v6 + 127) >> 8;
        row[6] = (v1 - v6 + 127) >> 8;
        row[2] = (v2 + v5 + 127) >> 8;
        row[5] = (v2 - v5 + 127) >> 8;
        row[4] = (v3 + v4 + 127) >> 8;
        row[3] = (v3 - v4 + 127) >> 8;
        work += 8;
        row += pitch;
    }
}
