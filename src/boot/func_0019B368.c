/* func_0019B368 -- 56 bytes.
 *
 * A function of the boot executable at 0x0019B368; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Takes a timer out of the list of waiting timers and returns the one that
 * followed it.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED96F0.c.
 */

struct TimerLink {
    struct TimerLink *next;
    struct TimerLink *previous;
};
extern struct TimerLink *D_001D1170;

struct TimerLink *func_0019B368(struct TimerLink *timer)
{
    struct TimerLink *next = timer->next;
    if (timer->previous != 0) {
        timer->previous->next = next;
    } else {
        D_001D1170 = next;
    }
    if (next != 0)
        next->previous = timer->previous;
    timer->previous = 0;
    return next;
}
