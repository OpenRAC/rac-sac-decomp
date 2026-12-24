/* func_00103E00 -- 100 bytes.
 *
 * A function of the boot executable at 0x00103E00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs the work done on entering the current state: state 2 calls
 * func_00103ED8 and sets D_001AAE3C to 1, state 4 calls func_00103FF0. States
 * 0, 1, 3 and 5 do nothing; they have their own entries in the jump table of
 * the executable.
 */

extern int D_001AAE3C;
extern int func_001039F0(void);
extern void func_00103ED8(void);
extern void func_00103FF0(void);

void func_00103E00(void)
{
    switch (func_001039F0()) {
    case 0:
    case 1:
    case 3:
    case 5:
        break;
    case 2:
        func_00103ED8();
        D_001AAE3C = 1;
        break;
    case 4:
        func_00103FF0();
        break;
    }
}
