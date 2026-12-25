/* func_00127070 -- 60 bytes.
 *
 * A function of the boot executable at 0x00127070; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the state of a timer to 1 and returns 1 when the state is 1 or
 * 2. Returns 0 for any other state or a null pointer. The retail code also
 * stores 1 when the state is already 1.
 *
 * The state is volatile because the reply handler of the link reads it at
 * interrupt time.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/boot/RAD_IOPStartSound.c.
 */

struct iop_timer {
    volatile int state;                     /* 0x00 */
    void (*callback)(struct iop_timer *);   /* 0x04 */
    unsigned int period;                    /* 0x08 */
    volatile unsigned int last;             /* 0x0C */
    struct iop_timer * volatile prev;       /* 0x10 */
    struct iop_timer * volatile next;       /* 0x14 */
};

int func_00127070(struct iop_timer *timer)
{
    if (timer != 0) {
        if (timer->state == 1 || timer->state == 2) {
            timer->state = 1;
            return 1;
        }
    }
    return 0;
}
