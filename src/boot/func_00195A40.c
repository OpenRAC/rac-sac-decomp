/* func_00195A40 -- 12 bytes.
 *
 * A function of the boot executable at 0x00195A40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases the semaphore whose number is in D_001D01AC.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_cleanup.c.
 */

extern int D_001D01AC;
extern int func_00190D80(int semaphore);

void func_00195A40(void) {
    func_00190D80(D_001D01AC);
}
