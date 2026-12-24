/* func_00132350 -- 52 bytes.
 *
 * A function of the boot executable at 0x00132350; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Transforms two complex samples, stored as four values, in place: the first
 * becomes their sum and the second their difference.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EBA0A8.c.
 */

void func_00132350(float *values)
{
    float first = values[0];
    float third = values[2];
    float second = values[1];
    float fourth = values[3];

    values[2] = first - third;
    values[0] = first + third;
    values[3] = second - fourth;
    values[1] = second + fourth;
}
