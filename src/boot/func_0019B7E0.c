/* func_0019B7E0 -- 188 bytes.
 *
 * A function of the boot executable at 0x0019B7E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Frees a timer. Takes it out of the list of waiting timers when it has a
 * handler, clears it and puts it back on the free list. Returns 0, 0x80000010
 * when its own handler is being called or 0x80008002 for a wrong number.
 */

typedef unsigned long TimerTick;

typedef struct TimerCounter {
    struct TimerCounter *next;
    struct TimerCounter *prev;
    volatile unsigned int id;       /* 0x08, shared with the timer interrupt */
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
extern TimerCounter *func_0019B368(TimerCounter *timer);

int func_0019B7E0(int id)
{
    TimerCounter *timer = (TimerCounter *)(((unsigned int)id >> 10) << 6);

    if (id < 0 || (id & 0x3FF) != timer->id) {
        return 0x80008002;
    }
    if (D_001D1158.active == id) {
        return 0x80000010;
    }
    if (timer->flags & 2) {
        TimerCounter *next = func_0019B368(timer);

        if (D_001D1158.pending == timer) {
            D_001D1158.pending = next;
        }
    }
    timer->id = 0;
    timer->flags = 0;
    timer->next = D_001D1158.free;
    D_001D1158.free = timer;
    D_001D1158.used--;
    return 0;
}
