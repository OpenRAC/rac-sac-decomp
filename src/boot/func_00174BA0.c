/* func_00174BA0 -- 32 bytes.
 *
 * A function of the boot executable at 0x00174BA0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Destroys the static objects of one source file: calls func_001743A8 with the
 * flag 0 and the default priority 0xFFFF.
 */

extern void func_001743A8(int initialize, unsigned int priority);

void func_00174BA0(void)
{
    func_001743A8(0, 0xFFFF);
}
