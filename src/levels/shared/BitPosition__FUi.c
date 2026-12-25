/* BitPosition__FUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the position of the lowest set bit of a mask, or -1 when no bit is
 * set.
 */

int BitPosition__FUi(unsigned int mask)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (mask & (1 << i)) {
            return i;
        }
    }
    return -1;
}
