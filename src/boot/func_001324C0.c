/* func_001324C0 -- 116 bytes.
 *
 * A function of the boot executable at 0x001324C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reorders eight complex samples in place. It combines the bit-reversed order
 * with a reversal of all samples after the first.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EBA218.c.
 */

void func_001324C0(float *samples)
{
    float re1 = samples[2];
    float im1 = samples[3];
    float re2 = samples[4];
    float im2 = samples[5];
    float re3 = samples[6];
    float im3 = samples[7];
    float re4 = samples[8];
    float im4 = samples[9];
    float re5 = samples[10];
    float im5 = samples[11];
    float re6 = samples[12];
    float im6 = samples[13];
    float re7 = samples[14];
    float im7 = samples[15];

    samples[2] = re7;
    samples[3] = im7;
    samples[4] = re3;
    samples[5] = im3;
    samples[6] = re5;
    samples[7] = im5;
    samples[8] = re1;
    samples[9] = im1;
    samples[10] = re6;
    samples[11] = im6;
    samples[12] = re2;
    samples[13] = im2;
    samples[14] = re4;
    samples[15] = im4;
}
