/* func_0019ADF0 -- 16 bytes.
 *
 * A function of the boot executable at 0x0019ADF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes a value to the compare register of hardware timer 2 through
 * func_0019AD60.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/SetT2_COMP.c.
 */

extern void func_0019AD60(volatile unsigned int *reg, unsigned int value);

void func_0019ADF0(unsigned int value) {
    func_0019AD60((volatile unsigned int *)0xB0001020, value);
}
