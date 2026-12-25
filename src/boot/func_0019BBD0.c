/* func_0019BBD0 -- 204 bytes.
 *
 * A function of the boot executable at 0x0019BBD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the elapsed time of a timer with interrupts disabled and returns the
 * old one. A running timer starts anew from the present time. Returns -1 for a
 * wrong number and while the handler of the timer is being called.
 * The retail code stores the new time separately for a running and a stopped
 * timer.
 */

typedef unsigned long TimerTick;

typedef struct TimerCounter {
    struct TimerCounter *next;
    struct TimerCounter *prev;
    unsigned int id;                /* 0x08 */
    unsigned int flags;             /* 0x0C, 1: runs, 2: has a handler */
    TimerTick start;                /* 0x10 */
    TimerTick elapsed;              /* 0x18 */
} TimerCounter;

typedef struct {
    TimerTick overflows;
    int interrupt_id;               /* 0x08 */
    int serial;                     /* 0x0C */
    int used;                       /* 0x10 */
    TimerCounter *free;             /* 0x14 */
    TimerCounter *head;             /* 0x18 */
    volatile int active;            /* 0x1C, written by the timer interrupt */
    TimerCounter *pending;          /* 0x20, next timer of the interrupt */
} TimerState;

extern TimerState D_001D1158;
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern TimerTick func_0019B658(void);

long func_0019BBD0(int id, long value)
{
    TimerCounter *timer = (TimerCounter *)(((unsigned int)id >> 10) << 6);
    int enabled = func_0019A4F0();
    long old;

    if (id < 0 || (id & 0x3FF) != timer->id || D_001D1158.active == id) {
        if (enabled) {
            func_0019A540();
        }
        return -1;
    }
    old = timer->elapsed;
    if (timer->flags & 1) {
        TimerTick now = func_0019B658();

        old += now - timer->start;
        timer->start = now;
        timer->elapsed = value;
    } else {
        timer->elapsed = value;
    }
    if (enabled) {
        func_0019A540();
    }
    return old;
}
