/* func_0016C4E0 -- 32 bytes.
 *
 * A function of the boot executable at 0x0016C4E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the static objects of one source file: calls func_0016BFE0 with
 * the flag 1 and the default priority 0xFFFF.
 */

extern void func_0016BFE0(int initialize, unsigned int priority);

void func_0016C4E0(void)
{
    func_0016BFE0(1, 0xFFFF);
}
