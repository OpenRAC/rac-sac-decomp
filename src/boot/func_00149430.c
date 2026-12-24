/* func_00149430 -- 32 bytes.
 *
 * A function of the boot executable at 0x00149430; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the static objects of one source file: calls func_001492C8 with
 * the flag 1 and the default priority 0xFFFF.
 */

extern void func_001492C8(int initialize, unsigned int priority);

void func_00149430(void)
{
    func_001492C8(1, 0xFFFF);
}
