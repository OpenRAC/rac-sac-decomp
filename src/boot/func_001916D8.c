/* func_001916D8 -- 20 bytes.
 *
 * A function of the boot executable at 0x001916D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rounds the first and the last address down to the start of their cache lines
 * of 64 bytes and calls func_001915B0, which goes through the data cache for
 * that range.
 */

extern void func_001915B0(unsigned int first, unsigned int last);

void func_001916D8(unsigned int first, unsigned int last)
{
    func_001915B0(first & ~63, last & ~63);
}
