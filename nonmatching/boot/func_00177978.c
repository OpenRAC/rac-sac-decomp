/* SCUS_976.23 0x00177978, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00177984 (24 bytes linked). Recheck accesses and
 * their order before retrying.
 */

int func_00177978(int value)
{
    volatile int *reg = (volatile int *)0x1000E060;
    int previous = *reg;

    *reg = value;
    return previous;
}
