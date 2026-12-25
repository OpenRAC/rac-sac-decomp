/* func_00191A60 -- 216 bytes.
 *
 * A function of the boot executable at 0x00191A60; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Body of the helper thread that func_00191B38 starts. For each signal of its
 * semaphore it takes the next of 512 queue entries and wakes a thread, rotates a
 * ready queue or suspends a thread. An unknown operation prints an error text.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED1808.c.
 */

#define QUEUE_LENGTH 512

typedef struct {
    unsigned char operation;
    unsigned char thread;
} ThreadRequest;

typedef struct {
    unsigned int read_index;             /* 0x00 */
    unsigned int write_index;            /* 0x04 */
    ThreadRequest request[QUEUE_LENGTH]; /* 0x08 */
} ThreadRequestQueue;

extern int D_0028F450; /* semaphore of the helper thread */
extern int func_00190DA0(int semaphore);
extern int func_00190C90(int thread);
extern int func_00190C10(int priority);
extern int func_00190CD0(int thread);
extern void func_00193890(const char *format, ...);

void func_00191A60(ThreadRequestQueue *queue)
{
    unsigned int index;

    for (;;) {
        func_00190DA0(D_0028F450);
        index = queue->read_index % QUEUE_LENGTH;
        queue->read_index = index + 1;
        switch (queue->request[index].operation) {
        case 0:
            func_00190C90(queue->request[index].thread);
            break;
        case 1:
            func_00190C10(queue->request[index].thread);
            break;
        case 2:
            func_00190CD0(queue->request[index].thread);
            break;
        default:
            func_00193890("## internel error in libkernl.a!\n");
            break;
        }
    }
}
