/* func_00191818 -- 20 bytes.
 *
 * A function of the boot executable at 0x00191818; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rounds the first and the last address down to the start of their cache lines
 * of 64 bytes and calls func_001916F0, which goes through the data cache for
 * that range.
 */

extern void func_001916F0(unsigned int first, unsigned int last);

void func_00191818(unsigned int first, unsigned int last)
{
    func_001916F0(first & ~63, last & ~63);
}
