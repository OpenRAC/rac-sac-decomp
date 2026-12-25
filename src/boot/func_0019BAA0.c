/* func_0019BAA0 -- 220 bytes.
 *
 * A function of the boot executable at 0x0019BAA0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stops a timer. Adds the time since its start to the elapsed time and, when
 * it has a handler, takes it out of the list of waiting timers and sets the
 * compare register again. Returns 1, 0 when the timer does not run, 0x80000010
 * when its own handler is being called or 0x80008002 for a wrong number.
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
extern TimerTick func_0019B658(void);
extern TimerCounter *func_0019B368(TimerCounter *timer);
extern void func_0019B150(TimerTick now);

int func_0019BAA0(int id)
{
    TimerCounter *timer = (TimerCounter *)(((unsigned int)id >> 10) << 6);
    TimerTick now;
    unsigned int flags;

    if (id < 0 || (id & 0x3FF) != timer->id) {
        return 0x80008002;
    }
    if (D_001D1158.active == id) {
        return 0x80000010;
    }
    if (!(timer->flags & 1)) {
        return 0;
    }
    now = func_0019B658();
    flags = timer->flags;
    timer->elapsed += now - timer->start;
    timer->flags = flags & ~1;
    if (flags & 2) {
        TimerCounter *next = func_0019B368(timer);

        if (D_001D1158.pending == timer) {
            D_001D1158.pending = next;
        }
        func_0019B150(now);
    }
    return 1;
}
