/* func_FE_0D4DC0 -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts one byte of packed decimal digits to its binary value.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC5D28.c.
 */

unsigned char func_FE_0D4DC0(unsigned char value)
{
    unsigned char tens = value >> 4;
    unsigned char excess = tens * 6;

    return value - excess;
}
