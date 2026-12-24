/* func_00174B80 -- 32 bytes.
 *
 * A function of the boot executable at 0x00174B80; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the static objects of one source file: calls func_001743A8 with
 * the flag 1 and the default priority 0xFFFF.
 */

extern void func_001743A8(int initialize, unsigned int priority);

void func_00174B80(void)
{
    func_001743A8(1, 0xFFFF);
}
