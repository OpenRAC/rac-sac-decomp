/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/SetTimerHandler.c
 */

/* func_0019BF08 0x01ED9DC0 -- interrupt-safe wrapper around the interrupt-context timer handler setter. */
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern int func_0019BDF8(int id, int a, int b, int c);

int func_0019BF08(int id, int a, int b, int c) {
    int was;
    int r;

    was = func_0019A4F0();
    r = func_0019BDF8(id, a, b, c);
    if (was != 0) func_0019A540();
    return r;
}
