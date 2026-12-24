/* func_00182868 -- 44 bytes.
 *
 * A function of the boot executable at 0x00182868; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts a number from 0 to 99 to binary-coded decimal.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC5CF8.c.
 */

unsigned char func_00182868(unsigned char value)
{
    unsigned int tens = (unsigned int)value / 10;
    return value + 6 * tens;
}
