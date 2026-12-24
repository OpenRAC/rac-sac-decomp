/* func_001269E0 -- 140 bytes.
 *
 * A function of the boot executable at 0x001269E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Marks an open-file request as pending with a result of -1 and appends it to
 * the end of the file request queue with interrupts disabled, then wakes the
 * queue. Returns 0 when the link is not running and 1 otherwise.
 *
 * The state and the links of a request are volatile because the reply handler
 * of the link changes them at interrupt time.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/RAD_IOPQueueAsyncOpenFile.c.
 */

struct iop_req {
    volatile int state;                /* 0x00 */
    int result;                        /* 0x04 */
    int field_08;                      /* 0x08 */
    int pad_c[3];
    struct iop_req * volatile prev;    /* 0x18 */
    struct iop_req * volatile next;    /* 0x1C */
};

extern int D_001B7900;
extern struct iop_req D_00288BD8;
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern void func_00124C58(void);

int func_001269E0(struct iop_req *req)
{
    int old;

    if (D_001B7900 == 0)
        return 0;
    old = func_0019A4F0();
    req->state = 1;
    req->result = -1;
    req->field_08 = 0;
    req->prev = D_00288BD8.prev;
    D_00288BD8.prev = req;
    req->prev->next = req;
    req->next = &D_00288BD8;
    if (old)
        func_0019A540();
    func_00124C58();
    return 1;
}
