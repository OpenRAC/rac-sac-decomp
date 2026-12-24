/* func_001320D0 -- 68 bytes.
 *
 * A function of the boot executable at 0x001320D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Puts eight complex samples, stored as sixteen values, into bit-reversed
 * order in place. It exchanges the samples 1 and 4 and the samples 3 and 6;
 * the others stay where they are.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB9E28.c.
 */

void func_001320D0(float *values)
{
    float third = values[2];
    float fourth = values[3];
    float seventh = values[6];
    float eighth = values[7];
    float ninth = values[8];
    float tenth = values[9];
    float thirteenth = values[12];
    float fourteenth = values[13];

    values[2] = ninth;
    values[3] = tenth;
    values[6] = thirteenth;
    values[7] = fourteenth;
    values[8] = third;
    values[9] = fourth;
    values[12] = seventh;
    values[13] = eighth;
}
