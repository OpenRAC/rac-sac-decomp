/* func_0019B150 -- 400 bytes.
 *
 * A function of the boot executable at 0x0019B150; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the compare register of hardware timer 2 for the next timer that ends.
 * Does nothing while a timer function runs. Without a waiting timer it sets
 * the register to 0. Timers that end within 0x7333 ticks of each other are
 * taken together, and a time that is too close is moved to 0x7333 ticks from
 * now.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED94D8.c.
 */

typedef unsigned long TimerTick;

typedef struct TimerCounter {
    struct TimerCounter *next;
    struct TimerCounter *prev;
    unsigned int id;
    unsigned int flags;
    TimerTick start;                /* 0x10 */
    TimerTick elapsed;              /* 0x18 */
    TimerTick alarm_ticks;          /* 0x20 */
} TimerCounter;

typedef struct {
    unsigned char reserved_00[0x18];
    TimerCounter *head;             /* 0x18 */
    int current;                    /* 0x1C */
} TimerState;

#define T2_COUNT (*(volatile unsigned int *)0x10001000)
#define T2_MODE (*(volatile unsigned int *)0x10001010)
#define MARGIN 0x7333

extern TimerState D_001D1158;
extern void func_0019ADE0(unsigned int value);
extern void func_0019ADF0(unsigned int value);

void func_0019B150(TimerTick now)
{
    TimerCounter *timer = D_001D1158.head;
    TimerTick expiry;
    TimerTick other;
    unsigned int mode;
    int shift;

    if (D_001D1158.current >= 0)
        return;
    mode = T2_MODE;
    if (timer == 0) {
        func_0019ADF0(0);
        func_0019ADE0(mode & ~0x800);
        return;
    }
    expiry = timer->alarm_ticks + timer->start - timer->elapsed;
    for (timer = timer->next; timer != 0; timer = timer->next) {
        other = timer->alarm_ticks + timer->start - timer->elapsed;
        if (other < expiry + MARGIN)
            expiry = other;
        else
            break;
    }
    shift = mode & 3;
    if ((long)(expiry - now) < MARGIN) {
        func_0019ADF0(T2_COUNT + (int)((TimerTick)MARGIN >> (shift * 4)));
        func_0019ADE0(mode & ~0x800);
        return;
    }
    func_0019ADE0(mode & ~0x800);
    func_0019ADF0((int)(expiry >> (shift * 4)));
}
