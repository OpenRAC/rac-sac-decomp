/* func_00126FE8 -- 132 bytes.
 *
 * A function of the boot executable at 0x00126FE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Marks a timer as registered and inserts it at the head of the timer list
 * with interrupts disabled. Returns 0 when the link is not running or the
 * timer has no callback, and 1 otherwise.
 *
 * The state and the links are volatile because the reply handler of the link
 * walks the list at interrupt time.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/boot/RAD_IOPQueueAsyncReadAtTop.c.
 */

struct iop_timer {
    volatile int state;                     /* 0x00 */
    void (*callback)(struct iop_timer *);   /* 0x04 */
    unsigned int period;                    /* 0x08 */
    volatile unsigned int last;             /* 0x0C */
    struct iop_timer * volatile prev;       /* 0x10 */
    struct iop_timer * volatile next;       /* 0x14 */
};

extern int D_001B7900;
extern struct iop_timer D_00288CD0;
extern int func_0019A4F0(void);
extern int func_0019A540(void);

int func_00126FE8(struct iop_timer *timer)
{
    int old;

    if (D_001B7900 && timer->callback) {
        old = func_0019A4F0();
        timer->state = 1;
        timer->next = D_00288CD0.next;
        D_00288CD0.next = timer;
        timer->next->prev = timer;
        timer->prev = &D_00288CD0;
        if (old)
            func_0019A540();
        return 1;
    }
    return 0;
}
