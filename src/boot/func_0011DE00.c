/* func_0011DE00 -- 28 bytes.
 *
 * A function of the boot executable at 0x0011DE00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives waiting time to the background callbacks of the movie library.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EA7410.c.
 */

extern void func_00122030(void);

void func_0011DE00(void)
{
    func_00122030();
}
