/* func_0014A258 -- 104 bytes.
 *
 * A function of the boot executable at 0x0014A258; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Takes a lock: waits for its semaphore unless the calling thread already owns
 * it, then adds one to its depth. Returns 37 without a lock, otherwise 0.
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

extern int func_00190C50(void);
extern int func_00190DA0(int semaphore);

int func_0014A258(Lock *lock)
{
    unsigned int thread;

    if (!lock) return 37;
    thread = func_00190C50();
    if (thread != lock->owner) {
        func_00190DA0(lock->semaphore);
        lock->owner = thread;
    }
    lock->depth++;
    return 0;
}
