/* func_0019B940 -- 92 bytes.
 *
 * A function of the boot executable at 0x0019B940; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reports the numbers of used and free timers with interrupts disabled.
 */

extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern int func_0019B8F0(int *used, int *unused);

int func_0019B940(int *used, int *unused)
{
    int enabled = func_0019A4F0();
    int result = func_0019B8F0(used, unused);

    if (enabled) {
        func_0019A540();
    }
    return result;
}
