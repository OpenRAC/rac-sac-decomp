/* func_00125B98 -- 688 bytes.
 *
 * A function of the boot executable at 0x00125B98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Cancels all asynchronous open-file and read requests of one owner. With
 * interrupts disabled it unlinks every queued request whose owner matches,
 * marks it with state 3 and collects those that have a completion callback,
 * and it also marks the active requests when they belong to the owner. Then
 * it calls the collected callbacks unless they are disabled, waits until the
 * active requests are finished and returns the number of canceled requests.
 * Returns 0 when the link is not running.
 *
 * The states, the links and the words of the link are volatile because the
 * reply handler changes them at interrupt time.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/boot/RAD_IOPCancelFileAsyncs.c.
 */

struct open_req {
    volatile int state;                     /* 0x00 */
    int result;                             /* 0x04 */
    int pad_8[2];
    int owner;                              /* 0x10 */
    void (*complete)(struct open_req *);    /* 0x14 */
    struct open_req * volatile prev;        /* 0x18 */
    struct open_req * volatile next;        /* 0x1C */
};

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
extern struct open_req D_00288BB8;
extern struct open_req D_00288BD8;
extern struct read_req D_00288BF8;
extern struct read_req D_00288C20;
extern struct open_req * volatile D_00288CC8;
extern struct read_req * volatile D_00288CCC;
extern int func_0019A4F0(void);
extern int func_0019A540(void);

int func_00125B98(int owner)
{
    struct open_req *open;
    struct read_req *read;
    int count = 0;
    struct open_req *canceled_opens = 0;
    struct read_req *canceled_reads = 0;
    struct open_req *next_open;
    struct read_req *next_read;
    int old;

    if (D_001B7900 == 0)
        return 0;
    old = func_0019A4F0();
    for (open = D_00288BD8.prev; open != &D_00288BB8; open = open->prev) {
        if (open->owner == owner) {
            void (*complete)(struct open_req *) = open->complete;

            open->prev->next = open->next;
            open->next->prev = open->prev;
            open->state = 3;
            if (complete) {
                open->next = canceled_opens;
                canceled_opens = open;
            }
            count++;
        }
    }
    for (read = D_00288C20.prev; read != &D_00288BF8; read = read->prev) {
        if (read->owner == owner) {
            void (*complete)(struct read_req *) = read->complete;

            read->prev->next = read->next;
            read->next->prev = read->prev;
            read->state = 3;
            if (complete) {
                read->next = canceled_reads;
                canceled_reads = read;
            }
            count++;
        }
    }
    open = 0;
    if (D_00288CC8 && D_00288CC8->owner == owner) {
        open = D_00288CC8;
        open->state = 3;
        count++;
    }
    read = 0;
    if (D_00288CCC && D_00288CCC->owner == owner) {
        read = D_00288CCC;
        read->state = 3;
        count++;
    }
    if (old)
        func_0019A540();
    next_open = canceled_opens;
    while (next_open) {
        struct open_req *done = next_open;
        void (*complete)(struct open_req *);

        next_open = next_open->next;
        complete = done->complete;
        if (complete && !D_001B7904)
            complete(done);
    }
    next_read = canceled_reads;
    while (next_read) {
        struct read_req *done = next_read;
        void (*complete)(struct read_req *);

        next_read = next_read->next;
        complete = done->complete;
        if (complete && !D_001B7904)
            complete(done);
    }
    if (open) {
        for (;;) {
            if (open != D_00288CC8)
                break;
        }
    }
    if (read) {
        for (;;) {
            if (read != D_00288CCC)
                break;
        }
    }
    return count;
}
