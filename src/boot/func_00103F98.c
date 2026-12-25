/* func_00103F98 -- 28 bytes.
 *
 * A function of the boot executable at 0x00103F98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds one to a global word and clears another one.
 */

extern int D_001AAE40;
extern int D_001AAE54;

void func_00103F98(void)
{
    D_001AAE54++;
    D_001AAE40 = 0;
}
