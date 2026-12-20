/* func_FE_0D2E00 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC5140.c (commit 3470a58cb).
 */

/*
 * Checks complete 128-byte blocks with three ECC bytes per block. It returns
 * the first negative checker result and otherwise returns zero.
 * The per-block helper may correct one bit in the mutable data block.
 * Its negative result stops the page check immediately.
 */
extern int func_FE_0D2CE8(unsigned char *data, const unsigned char *ecc);

int func_FE_0D2E00(int bytes, unsigned char *data, const unsigned char *ecc)
{
    int blocks = bytes / 128;
    int i;

    for (i = 0; i < blocks; ++i) {
        int result = func_FE_0D2CE8(data, ecc);

        if (result < 0)
            return result;
        data += 128;
        ecc += 3;
    }
    return 0;
}
