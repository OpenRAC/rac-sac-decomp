/* func_0019ABA8 -- 40 bytes.
 *
 * A function of the boot executable at 0x0019ABA8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Ends the program with a status. Sets up the address translation again and
 * passes the status to the kernel.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/kernel_exit.c.
 */

extern void func_0019AAE8(void);
extern void func_00190980(int status);

void func_0019ABA8(int status)
{
    func_0019AAE8();
    func_00190980(status);
}
