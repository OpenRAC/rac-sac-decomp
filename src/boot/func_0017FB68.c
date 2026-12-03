/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/matherr.c
 */

/* func_0017FB68 0x01EA2E40..0x01EA2E68 */
extern int func_00114978(double a, double b);
int func_0017FB68(void *x) {
    double d = *(double *)((char *)x + 8);
    func_00114978(d, d);
    return 0;
}
