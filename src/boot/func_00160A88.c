/* func_00160A88 -- 32 bytes.
 *
 * A function of the boot executable at 0x00160A88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the static objects of one source file: calls func_001605F0 with
 * the flag 1 and the default priority 0xFFFF.
 */

extern void func_001605F0(int initialize, unsigned int priority);

void func_00160A88(void)
{
    func_001605F0(1, 0xFFFF);
}
