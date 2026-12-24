/* func_00167560 -- 32 bytes.
 *
 * A function of the boot executable at 0x00167560; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the static objects of one source file: calls func_001672C0 with
 * the flag 1 and the default priority 0xFFFF.
 */

extern void func_001672C0(int initialize, unsigned int priority);

void func_00167560(void)
{
    func_001672C0(1, 0xFFFF);
}
