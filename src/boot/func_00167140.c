/* func_00167140 -- 32 bytes.
 *
 * A function of the boot executable at 0x00167140; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the static objects of one source file: calls func_00166FC0 with
 * the flag 1 and the default priority 0xFFFF.
 */

extern void func_00166FC0(int initialize, unsigned int priority);

void func_00167140(void)
{
    func_00166FC0(1, 0xFFFF);
}
