/* func_0019AF58 -- 184 bytes.
 *
 * A function of the boot executable at 0x0019AF58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Shuts down the timer service. Removes the interrupt handler of hardware
 * timer 2 and, when the kernel answers 0 to that, disables the interrupt and
 * resets the mode and the count of the timer. Returns 0, 0x80008001 when the
 * service is not running or 0x80000010 while timer counters are in use.
 */

typedef unsigned long TimerTick;

typedef struct {
    TimerTick overflows;
    int interrupt_id;               /* 0x08 */
    int serial;                     /* 0x0C */
    volatile int used;              /* 0x10, changed by timer interrupts */
} TimerState;

extern TimerState D_001D1158;
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern void func_0019ADE0(unsigned int value);
extern void func_0019ADD0(unsigned int value);
extern int func_00190A60(int cause, int id);
extern int func_00191840(int cause);

int func_0019AF58(void)
{
    int enabled;

    if (D_001D1158.interrupt_id < 0)
        return 0x80008001;
    if (D_001D1158.used != 0)
        return 0x80000010;

    enabled = func_0019A4F0();
    if (func_00190A60(11, D_001D1158.interrupt_id) == 0) {
        func_00191840(11);
        func_0019ADE0(0xC00);
        func_0019ADD0(0);
    }
    D_001D1158.interrupt_id = -1;
    D_001D1158.overflows = 0;
    if (enabled)
        func_0019A540();
    return 0;
}
