/* func_00116F98 -- 16 bytes.
 *
 * A function of the boot executable at 0x00116F98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Default handler for an unexpected exception: it calls func_00116F80, which
 * ends the program, and does not return.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/__default_terminate.c.
 */

extern void func_00116F80(void) __attribute__((noreturn));

void func_00116F98(void)
{
    func_00116F80();
}
