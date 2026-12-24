/* func_0014A1E8 -- 112 bytes.
 *
 * A function of the boot executable at 0x0014A1E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Deletes the semaphore of a lock and releases the lock unless it is the static
 * one. Returns 37 without a lock, otherwise 0.
 */

typedef struct Pool Pool;

typedef struct System {
    int unk_00;
    Pool *pool;             /* 0x04 */
} System;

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

extern System *D_001B7E50;
extern const char D_00200AD0[];
extern Lock D_001B7E68;
extern void func_00138FD8(Pool *pool, void *block, const char *file, int line, unsigned int type);
extern int func_00190D70(int semaphore);

int func_0014A1E8(Lock *lock)
{
    if (!lock) return 37;
    func_00190D70(lock->semaphore);
    lock->semaphore = -1;
    if (lock != &D_001B7E68) func_00138FD8(D_001B7E50->pool, lock, D_00200AD0, 1023, 0);
    return 0;
}
