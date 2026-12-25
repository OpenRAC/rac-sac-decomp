/* func_0019BD38 -- 108 bytes.
 *
 * A function of the boot executable at 0x0019BD38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the elapsed time of a timer, for a running one with the time since
 * its start. Returns -1 for a wrong number.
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

extern TimerTick func_0019B658(void);

long func_0019BD38(int id)
{
    TimerCounter *timer = (TimerCounter *)(((unsigned int)id >> 10) << 6);
    long elapsed;

    if (id < 0 || (id & 0x3FF) != timer->id) {
        return -1;
    }
    elapsed = timer->elapsed;
    if (timer->flags & 1) {
        elapsed += func_0019B658() - timer->start;
    }
    return elapsed;
}
