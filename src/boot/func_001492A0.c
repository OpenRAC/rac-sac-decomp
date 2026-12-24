/* func_001492A0 -- 40 bytes.
 *
 * A function of the boot executable at 0x001492A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds 84 to entry 13 of the table with func_001494C8 and returns 0. The first
 * parameter is not used.
 */

extern void func_001494C8(int *values, int index, int delta);

int func_001492A0(void *self, int *values)
{
    func_001494C8(values, 13, 84);
    return 0;
}
