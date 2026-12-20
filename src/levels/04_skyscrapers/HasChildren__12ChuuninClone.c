/* HasChildren__12ChuuninClone -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 when either of the first two child slots at offset 0x10 is nonzero.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_1599A8.c.
 */

int HasChildren__12ChuuninClone(char *self)
{
    unsigned int *slot = (unsigned int *)(self + 0x10);
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (*slot != 0)
            return 1;
        slot++;
    }
    return 0;
}
