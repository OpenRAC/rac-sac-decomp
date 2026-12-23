/* func_FE_088DF8 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the base 2 logarithm of a texture dimension, rounded up.
 */

int func_FE_088DF8(int size)
{
    int bit;

    for (bit = 31; bit > 0; bit--) {
        if ((size >> bit) & 1)
            break;
    }
    return bit + ((1 << bit) < size);
}
