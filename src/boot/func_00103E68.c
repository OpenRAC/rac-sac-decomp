/* func_00103E68 -- 104 bytes.
 *
 * A function of the boot executable at 0x00103E68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs the work done on leaving the current state: states 2 and 4 both call
 * func_00103F28, and state 4 also sets D_00206338 to 3. States 0, 1, 3 and 5
 * do nothing; they have their own entries in the jump table of the executable.
 */

extern int D_00206338;
extern int func_001039F0(void);
extern void func_00103F28(void);

void func_00103E68(void)
{
    switch (func_001039F0()) {
    case 0:
    case 1:
    case 3:
    case 5:
        break;
    case 2:
        func_00103F28();
        break;
    case 4:
        func_00103F28();
        D_00206338 = 3;
        break;
    }
}
