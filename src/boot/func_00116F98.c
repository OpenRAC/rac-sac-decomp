/* func_00116F98 -- 16 bytes.
 *
 * A function of the boot executable at 0x00116F98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Default handler for an unexpected exception: it calls terminate__Fv, which
 * ends the program, and does not return.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/__default_terminate.c.
 */

extern void terminate__Fv(void) __attribute__((noreturn));

void func_00116F98(void)
{
    terminate__Fv();
}
