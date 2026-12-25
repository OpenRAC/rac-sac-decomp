/* func_0019B010 -- 44 bytes.
 *
 * A function of the boot executable at 0x0019B010; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the clock selection of hardware timer 2, or 0x80008001 when the
 * timer service is not running.
 */

typedef unsigned long TimerTick;

typedef struct {
    TimerTick overflows;
    int interrupt_id;               /* 0x08 */
    int serial;                     /* 0x0C */
    int used;                       /* 0x10 */
} TimerState;

extern TimerState D_001D1158;

int func_0019B010(void)
{
    if (D_001D1158.interrupt_id < 0)
        return 0x80008001;
    return *(volatile unsigned int *)0x10001010 & 3;
}
