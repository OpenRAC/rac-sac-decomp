/* func_0011DD68 -- 28 bytes.
 *
 * A function of the boot executable at 0x0011DD68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the memory functions of the program, one to allocate and one to free,
 * to the library that keeps them.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/BinkSetMemory.c.
 */

extern void func_00121E98(int allocate, int release);

void func_0011DD68(int allocate, int release)
{
    func_00121E98(allocate, release);
}
