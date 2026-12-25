/* func_00126BA0 -- 276 bytes.
 *
 * A function of the boot executable at 0x00126BA0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Cancels one asynchronous read request. When it is the active request it is
 * marked with state 3 and the function waits until the reply handler has
 * finished it. When it is still queued it is unlinked with interrupts
 * disabled, marked with state 3, and its completion callback is called
 * unless callbacks are disabled. Returns 1 in both cases, and 0 when the
 * link is not running or the request is neither active nor queued.
 *
 * The state, the links and the active request are volatile because the reply
 * handler of the link changes them at interrupt time.
 */

struct read_req {
    volatile int state;                     /* 0x00 */
    volatile int result;                    /* 0x04 */
    int pad_8[3];
    int owner;                              /* 0x14 */
    int file;                               /* 0x18 */
    void (*complete)(struct read_req *);    /* 0x1C */
    struct read_req * volatile prev;        /* 0x20 */
    struct read_req * volatile next;        /* 0x24 */
};

extern int D_001B7900;
extern int D_001B7904;
extern struct read_req * volatile D_00288CCC;
extern int func_0019A4F0(void);
extern int func_0019A540(void);

int func_00126BA0(struct read_req *req)
{
    int old;

    if (D_001B7900 == 0)
        return 0;
    old = func_0019A4F0();
    if (req == D_00288CCC) {
        req->state = 3;
        if (old)
            func_0019A540();
        for (;;) {
            if (req != D_00288CCC)
                break;
        }
        return 1;
    }
    if (req->state == 1) {
        req->prev->next = req->next;
        req->next->prev = req->prev;
        req->state = 3;
        if (old)
            func_0019A540();
        if (req->complete && !D_001B7904)
            req->complete(req);
        return 1;
    }
    if (old)
        func_0019A540();
    return 0;
}
