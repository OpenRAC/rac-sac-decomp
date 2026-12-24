/* func_00149450 -- 32 bytes.
 *
 * A function of the boot executable at 0x00149450; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Destroys the static objects of one source file: calls func_001492C8 with the
 * flag 0 and the default priority 0xFFFF.
 */

extern void func_001492C8(int initialize, unsigned int priority);

void func_00149450(void)
{
    func_001492C8(0, 0xFFFF);
}
