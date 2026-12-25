/* func_001264B0 -- 408 bytes.
 *
 * A function of the boot executable at 0x001264B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Removes a timer from the timer list with interrupts disabled and points its
 * links at the two ends of the list. When its period was equal to the current
 * one, the shortest period of the remaining timers is searched. If that is
 * longer than the current one it becomes the current period, and the function
 * waits until the link is ready and sends it as command 3; the result of the
 * send is not used. Clears the state of the timer and returns the current
 * period. Returns 0 when the link is not running or the timer is not
 * registered.
 *
 * The state, the links, the ready word and the handler flag are volatile
 * because the reply handler of the link uses them at interrupt time.
 */

struct iop_timer {
    volatile int state;                     /* 0x00 */
    void (*callback)(struct iop_timer *);   /* 0x04 */
    unsigned int period;                    /* 0x08 */
    volatile unsigned int last;             /* 0x0C */
    struct iop_timer * volatile prev;       /* 0x10 */
    struct iop_timer * volatile next;       /* 0x14 */
};

struct PeriodPacket {
    unsigned int header[3];
    int command;
    unsigned int period;
};

extern int D_001B7900;
extern volatile int D_001B7908;
extern unsigned int D_001B790C;
extern struct PeriodPacket D_00288980;
extern int D_00288BA0;
extern volatile int D_00288BAC;
extern struct iop_timer D_00288CD0;
extern struct iop_timer D_00288CE8;
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern int func_00193FF8(int, void *, int, int, int, int);
extern int func_00194038(int, void *, int, int, int, int);

unsigned int func_001264B0(struct iop_timer *timer)
{
    int old;
    unsigned int lowest;
    struct iop_timer *other;
    int (*send)(int, void *, int, int, int, int);

    if (D_001B7900 && timer && (timer->state == 1 || timer->state == 2)) {
        old = func_0019A4F0();
        timer->prev->next = timer->next;
        timer->next->prev = timer->prev;
        timer->prev = &D_00288CD0;
        timer->next = &D_00288CE8;
        if (old)
            func_0019A540();
        if (timer->period == D_001B790C) {
            lowest = 0xFFFFFFFF;
            for (other = D_00288CD0.next; other != &D_00288CE8; other = other->next) {
                if (other->period < lowest)
                    lowest = other->period;
            }
            if (D_001B790C < lowest) {
                D_001B790C = lowest;
                for (;;) {
                    if (D_00288BAC != 0)
                        break;
                }
                D_00288980.command = 3;
                D_00288980.period = lowest;
                if (D_001B7908)
                    send = func_00194038;
                else
                    send = func_00193FF8;
                send(D_00288BA0, &D_00288980, sizeof(D_00288980), 0, 0, 0);
            }
        }
        timer->state = 0;
        return D_001B790C;
    }
    return 0;
}
