/* func_0019BCA0 -- 72 bytes.
 *
 * A function of the boot executable at 0x0019BCA0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the system time at which a running timer stood at 0: its start time
 * less the time that had elapsed before. Returns 0 when the timer does not run
 * and -1 for a wrong number.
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

long func_0019BCA0(int id)
{
    TimerCounter *timer = (TimerCounter *)(((unsigned int)id >> 10) << 6);

    if (id < 0 || (id & 0x3FF) != timer->id) {
        return -1;
    }
    if (timer->flags & 1) {
        return timer->start - timer->elapsed;
    }
    return 0;
}
