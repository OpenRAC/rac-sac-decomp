/* func_00100248 -- 8 bytes.
 *
 * A function of the boot executable at 0x00100248; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the exit status on to func_0019ABA8, which ends the program.
 */

extern void func_0019ABA8(int status);

void func_00100248(int status)
{
    func_0019ABA8(status);
}
