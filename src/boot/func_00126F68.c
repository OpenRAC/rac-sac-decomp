/* func_00126F68 -- 124 bytes.
 *
 * Returns the time in milliseconds from the cycle counter of the processor.
 * Each turn of the 32-bit counter adds 14564 milliseconds. Interrupts are
 * disabled while it updates the stored counter value.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/RADTimerRead.c.
 */

/* Reads the cycle counter of the processor. */
static __inline__ unsigned int EeCount(void)
{
    unsigned int r;

    __asm__ __volatile__("mfc0 %0,$9" : "=r"(r));
    return r;
}

extern int func_0019A4F0(void);
extern int func_0019A540(void);

/* The counter at the last call and the milliseconds of all turns of the counter. The function reads and writes both
 * with interrupts disabled. The completion callback of a background
 * read calls it too and is the second writer; so they are volatile. */
extern volatile unsigned int D_00288940;
extern volatile int D_00288944;

unsigned int func_00126F68(void)
{
    int enabled;
    unsigned int time;

    enabled = func_0019A4F0();
    time = EeCount();
    if (time < D_00288940)
        D_00288944 += 14564;
    D_00288940 = time;
    time = time / 0x48000 + D_00288944;
    if (enabled)
        func_0019A540();
    return time;
}
