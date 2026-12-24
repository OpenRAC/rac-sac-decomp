/* func_0019B2E0 -- 132 bytes.
 *
 * A function of the boot executable at 0x0019B2E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Inserts a timer into the list of waiting timers, which is sorted by end
 * time. A timer goes behind the ones that end at the same time.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED9668.c.
 */

typedef unsigned long TimerTick;

/* Prefix of a 0x40-byte timer counter. */
typedef struct TimerCounter {
    struct TimerCounter *next;
    struct TimerCounter *prev;
    unsigned int id;
    unsigned int flags;
    TimerTick start;
    TimerTick elapsed;
    TimerTick alarm_ticks;
} TimerCounter;

typedef struct {
    unsigned char before_head[0x18];
    TimerCounter *head;
} TimerQueueView;

/* The timer operations use the state base with the queue head at +0x18. */
extern TimerQueueView D_001D1158;

void func_0019B2E0(TimerCounter *timer)
{
    TimerTick expiry = timer->alarm_ticks + timer->start - timer->elapsed;
    TimerCounter *prev = 0;
    TimerCounter *next = D_001D1158.head;

    while (next != 0 && expiry >= next->alarm_ticks + next->start - next->elapsed) {
        prev = next;
        next = next->next;
    }
    timer->prev = prev;
    timer->next = next;
    if (next != 0)
        next->prev = timer;
    if (prev != 0)
        prev->next = timer;
    else
        D_001D1158.head = timer;
}
