/* func_FE_0D4D90 -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a value below 100 to binary-coded decimal.
 */

unsigned char func_FE_0D4D90(unsigned char value)
{
    return value / 10 * 6 + value;
}
