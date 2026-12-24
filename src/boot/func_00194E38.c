/* func_00194E38 -- 148 bytes.
 *
 * A function of the boot executable at 0x00194E38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Clears a remote-call queue record, stores the second argument in its first
 * word and appends it to the end of the list of queues. Runs with interrupts
 * off.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceSifSetRpcQueue.c.
 */

typedef struct sceSifRpcQueue {
    unsigned int unk_00[5];             /* 0x00 .. 0x13 */
    struct sceSifRpcQueue *link;        /* 0x14 */
} sceSifRpcQueue;

typedef struct sceSifRpcQueueRoot {
    unsigned int pad[10];               /* 0x00 .. 0x27 */
    sceSifRpcQueue *head;               /* 0x28 */
} sceSifRpcQueueRoot;

extern sceSifRpcQueueRoot D_002917C0;
extern int func_0019A4F0(void);
extern int func_0019A540(void);

void func_00194E38(sceSifRpcQueue *queue, int rpc) {
    sceSifRpcQueue *p;
    func_0019A4F0();
    queue->unk_00[0] = rpc;
    queue->unk_00[1] = 0;
    queue->unk_00[2] = 0;
    queue->unk_00[3] = 0;
    queue->unk_00[4] = 0;
    queue->link = 0;
    if (D_002917C0.head == 0) {
        D_002917C0.head = queue;
    } else {
        p = D_002917C0.head;
        while (p->link != 0)
            p = p->link;
        p->link = queue;
    }
    func_0019A540();
}
