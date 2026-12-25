/* func_0019B0D0 -- 124 bytes.
 *
 * A function of the boot executable at 0x0019B0D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stops hardware timer 2, which drives the system time, with interrupts
 * disabled. Returns 1, or 0 when the timer was not counting.
 */

extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern void func_0019ADE0(unsigned int value);

int func_0019B0D0(void)
{
    int enabled = func_0019A4F0();
    unsigned int mode = *(volatile unsigned int *)0x10001010;

    if (!(mode & 0x80)) {
        if (enabled)
            func_0019A540();
        return 0;
    }
    func_0019ADE0(mode & ~0xC80);
    if (enabled)
        func_0019A540();
    return 1;
}
