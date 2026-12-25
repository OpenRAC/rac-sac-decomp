/* func_00126098 -- 380 bytes.
 *
 * A function of the boot executable at 0x00126098; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Cancels all asynchronous reads of one file. With interrupts disabled it
 * unlinks every queued request of the file, marks it with state 3 and
 * collects those that have a completion callback, and it also marks the
 * active request when it belongs to the file. Then it calls the collected
 * callbacks unless they are disabled, waits until the active request is
 * finished and returns the number of canceled requests. Returns 0 when the
 * link is not running. The state, the links and the active request are
 * volatile because the reply handler changes them at interrupt time.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/RAD_IOPCancelFileAsyncs.c.
 */
struct iop_req {
    volatile int state;                 /* 0x00 */
    volatile int result;                /* 0x04 */
    int pad_8[4];
    int file;                           /* 0x18 */
    void (*complete)(struct iop_req *); /* 0x1C */
    struct iop_req * volatile prev;     /* 0x20 */
    struct iop_req * volatile next;     /* 0x24 */
};

extern int D_001B7900;
extern int D_001B7904;
extern struct iop_req D_00288BF8;
extern struct iop_req D_00288C20;
extern struct iop_req * volatile D_00288CCC;
extern int func_0019A4F0(void);
extern int func_0019A540(void);

int func_00126098(int file)
{
    struct iop_req *req;
    int count = 0;
    struct iop_req *canceled = 0;
    struct iop_req *next;
    int old;

    if (D_001B7900 == 0)
        return 0;
    old = func_0019A4F0();
    for (req = D_00288C20.prev; req != &D_00288BF8; req = req->prev) {
        if (req->file == file) {
            void (*complete)(struct iop_req *) = req->complete;

            req->prev->next = req->next;
            req->next->prev = req->prev;
            req->state = 3;
            if (complete) {
                req->next = canceled;
                canceled = req;
            }
            count++;
        }
    }
    req = 0;
    if (D_00288CCC && D_00288CCC->file == file) {
        req = D_00288CCC;
        req->state = 3;
        count++;
    }
    if (old)
        func_0019A540();
    next = canceled;
    while (next) {
        struct iop_req *done = next;
        void (*complete)(struct iop_req *);

        next = next->next;
        complete = done->complete;
        if (complete && !D_001B7904)
            complete(done);
    }
    if (req) {
        for (;;) {
            if (req != D_00288CCC)
                break;
        }
    }
    return count;
}
