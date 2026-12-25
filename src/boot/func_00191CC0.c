/* func_00191CC0 -- 124 bytes.
 *
 * A function of the boot executable at 0x00191CC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks the helper thread of func_00191B38 to rotate the ready queue of a
 * priority: appends the request to the queue of 512 entries and signals the
 * semaphore of the thread. Returns the priority, or -1 when it is not below 128
 * or the helper thread does not exist.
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
extern int D_001D0110; /* number of the helper thread */
extern ThreadRequestQueue D_0028F458;
extern int func_00190D90(int semaphore);

int func_00191CC0(int priority)
{
    unsigned int index;

    if ((unsigned int)priority >= 128 || D_001D0110 == 0) {
        return -1;
    }
    index = D_0028F458.write_index % QUEUE_LENGTH;
    D_0028F458.write_index = index + 1;
    D_0028F458.request[index].operation = 1;
    D_0028F458.request[index].thread = priority;
    func_00190D90(D_0028F450);
    return priority;
}
