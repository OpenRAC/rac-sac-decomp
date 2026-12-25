/* ApeClamp__H3ZUcZiZi_RCX01RCX11RCX21_X01 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Limits a byte to a range; the bounds are compared as bytes.
 */

unsigned char ApeClamp__H3ZUcZiZi_RCX01RCX11RCX21_X01(
    const unsigned char *value, const int *minimum, const int *maximum)
{
    if (*value < (unsigned char)*minimum) return *minimum;
    if ((unsigned char)*maximum < *value) return *maximum;
    return *value;
}
