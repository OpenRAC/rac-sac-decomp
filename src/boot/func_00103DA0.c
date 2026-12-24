/* func_00103DA0 -- 96 bytes.
 *
 * A function of the boot executable at 0x00103DA0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Carries out a pending change of the current state. When the requested state
 * D_001AAE38 is the current one, D_001AAE34, the request is only cleared;
 * otherwise func_00103E68 is called, the request becomes the current state
 * and func_00103E00 is called.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E66AC8.c.
 */

extern int D_001AAE34;
extern int D_001AAE38;
extern void func_00103E68(void);
extern void func_00103E00(void);

void func_00103DA0(void)
{
    if (D_001AAE38 != 0) {
        if (D_001AAE38 == D_001AAE34) {
            D_001AAE38 = 0;
        } else {
            func_00103E68();
            D_001AAE34 = D_001AAE38;
            D_001AAE38 = 0;
            func_00103E00();
        }
    }
}
