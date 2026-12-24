/* func_0019B9A0 -- 172 bytes.
 *
 * A function of the boot executable at 0x0019B9A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts a timer. Stores the start time, marks the timer as running and, when
 * it has an alarm, inserts it into the list of waiting timers and sets the
 * compare register. Returns 0, 1 when the timer already runs, 0x80000010 when
 * its own function is being called or 0x80008002 for a wrong number.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/iStartTimerCounter.c.
 */

typedef unsigned long TimerTick;

typedef struct TimerCounter {
    struct TimerCounter *next;
    struct TimerCounter *prev;
    unsigned int id;                /* 0x08 */
    unsigned int flags;             /* 0x0C */
    TimerTick start;                /* 0x10 */
} TimerCounter;

typedef struct {
    unsigned char pad_00[0x1C];
    volatile int active;            /* 0x1C, written by the timer interrupt */
} TimerState;

extern TimerState D_001D1158;
extern TimerTick func_0019B658(void);
extern void func_0019B2E0(TimerCounter *timer);
extern void func_0019B150(TimerTick now);

int func_0019B9A0(int id) {
    TimerCounter *timer = (TimerCounter *)(((unsigned int)id >> 10) << 6);
    TimerTick now;

    if (id < 0 || (id & 0x3FF) != timer->id) {
        return 0x80008002;
    }
    if (D_001D1158.active == id) {
        return 0x80000010;
    }
    if (timer->flags & 1) {
        return 1;
    }
    now = func_0019B658();
    timer->start = now;
    timer->flags |= 1;
    if (timer->flags & 2) {
        func_0019B2E0(timer);
        func_0019B150(now);
    }
    return 0;
}
