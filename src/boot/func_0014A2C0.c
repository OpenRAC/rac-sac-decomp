/* func_0014A2C0 -- 128 bytes.
 *
 * A function of the boot executable at 0x0014A2C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Leaves a lock once; when its depth reaches 0 it has no owner and its semaphore
 * is signalled. If the semaphore is already free, it calls func_001911F0 forever.
 * Returns 37 without a lock, otherwise 0.
 */

typedef struct SemaParam {
    int count;              /* 0x00 */
    int max_count;          /* 0x04 */
    int init_count;         /* 0x08 */
    int wait_threads;       /* 0x0C */
    unsigned int attr;      /* 0x10 */
    unsigned int option;    /* 0x14 */
} SemaParam;

typedef struct Lock {
    int semaphore;          /* 0x00 */
    SemaParam param;        /* 0x04 */
    unsigned int owner;     /* 0x1C */
    int depth;              /* 0x20 */
} Lock;

extern int func_00190DD0(int semaphore, SemaParam *status);
extern void func_001911F0(void);
extern int func_00190D80(int semaphore);

int func_0014A2C0(Lock *lock)
{
    SemaParam status;

    if (!lock) return 37;
    func_00190DD0(lock->semaphore, &status);
    if (status.count == 1) {
        for (;;) func_001911F0();
    }
    if (lock->depth == 0 || --lock->depth == 0) {
        lock->owner = 0xFFFFFFFF;
        func_00190D80(lock->semaphore);
    }
    return 0;
}
