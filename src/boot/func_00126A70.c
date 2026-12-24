/* func_00126A70 -- 148 bytes.
 *
 * A function of the boot executable at 0x00126A70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Marks a read request as pending and inserts it at the head of the read queue
 * with interrupts disabled. Wakes the queue unless a request is active.
 * Returns 0 when the link is not running and 1 otherwise.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/RAD_IOPQueueAsyncReadAtTop.c.
 */

struct iop_req {
    volatile int state;                    /* 0x00 */
    volatile int result;                   /* 0x04 */
    int pad_8[6];
    struct iop_req * volatile prev; /* 0x20 */
    struct iop_req * volatile next;         /* 0x24 */
};

extern int D_001B7900;
extern int D_001B7968;
extern struct iop_req D_00288BF8;
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern void func_00124C58(void);

int func_00126A70(struct iop_req *req)
{
    int old;

    if (D_001B7900 == 0)
        return 0;
    old = func_0019A4F0();
    req->state = 1;
    req->result = 0;
    req->next = D_00288BF8.next;
    D_00288BF8.next = req;
    req->next->prev = req;
    req->prev = &D_00288BF8;
    if (old)
        func_0019A540();
    if (D_001B7968 == 0)
        func_00124C58();
    return 1;
}
