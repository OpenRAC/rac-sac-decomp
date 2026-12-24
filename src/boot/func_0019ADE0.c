/* func_0019ADE0 -- 16 bytes.
 *
 * A function of the boot executable at 0x0019ADE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes a value to the mode register of hardware timer 2 through
 * func_0019AD60.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/SetT2_MODE.c.
 */

extern void func_0019AD60(volatile unsigned int *reg, unsigned int value);

void func_0019ADE0(unsigned int value) {
    func_0019AD60((volatile unsigned int *)0xB0001010, value);
}
