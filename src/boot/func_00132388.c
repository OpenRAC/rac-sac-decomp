/* func_00132388 -- 308 bytes.
 *
 * A function of the boot executable at 0x00132388; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reorders sixteen complex samples in place. It combines the bit-reversed
 * order with a reversal of all samples after the first.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EBA0E0.c.
 */

void func_00132388(float *samples)
{
    float re1 = samples[2], im1 = samples[3];
    float re2 = samples[4], im2 = samples[5];
    float re3 = samples[6], im3 = samples[7];
    float re4 = samples[8], im4 = samples[9];
    float re5 = samples[10], im5 = samples[11];
    float re6 = samples[12], im6 = samples[13];
    float re7 = samples[14], im7 = samples[15];
    float re8 = samples[16], im8 = samples[17];
    float re9 = samples[18], im9 = samples[19];
    float re10 = samples[20], im10 = samples[21];
    float re11 = samples[22], im11 = samples[23];
    float re12 = samples[24], im12 = samples[25];
    float re13 = samples[26], im13 = samples[27];
    float re14 = samples[28], im14 = samples[29];
    float re15 = samples[30], im15 = samples[31];

    samples[2] = re15;
    samples[3] = im15;
    samples[4] = re7;
    samples[5] = im7;
    samples[6] = re11;
    samples[7] = im11;
    samples[8] = re3;
    samples[9] = im3;
    samples[10] = re13;
    samples[11] = im13;
    samples[12] = re5;
    samples[13] = im5;
    samples[14] = re9;
    samples[15] = im9;
    samples[16] = re1;
    samples[17] = im1;
    samples[18] = re14;
    samples[19] = im14;
    samples[20] = re6;
    samples[21] = im6;
    samples[22] = re10;
    samples[23] = im10;
    samples[24] = re2;
    samples[25] = im2;
    samples[26] = re12;
    samples[27] = im12;
    samples[28] = re4;
    samples[29] = im4;
    samples[30] = re8;
    samples[31] = im8;
}
