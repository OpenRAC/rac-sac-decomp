/* func_00166CD8 -- 32 bytes.
 *
 * A function of the boot executable at 0x00166CD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the static objects of one source file: calls func_00166A10 with
 * the flag 1 and the default priority 0xFFFF.
 */

extern void func_00166A10(int initialize, unsigned int priority);

void func_00166CD8(void)
{
    func_00166A10(1, 0xFFFF);
}
