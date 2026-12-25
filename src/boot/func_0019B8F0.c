/* func_0019B8F0 -- 80 bytes.
 *
 * A function of the boot executable at 0x0019B8F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reports how many of the 128 timers are in use and how many are free; either
 * pointer may be 0. Returns 0, or 0x80008001 when the timer service is not
 * running.
 */

typedef struct {
    unsigned char pad_00[0x08];
    int interrupt_id;               /* 0x08 */
    int serial;                     /* 0x0C */
    volatile int used;              /* 0x10, shared with the timer interrupt */
} TimerState;

extern TimerState D_001D1158;

int func_0019B8F0(int *used, int *unused)
{
    if (D_001D1158.interrupt_id < 0) {
        return 0x80008001;
    }
    if (used != 0) {
        *used = D_001D1158.used;
    }
    if (unused != 0) {
        *unused = 128 - D_001D1158.used;
    }
    return 0;
}
