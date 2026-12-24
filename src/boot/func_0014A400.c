/* func_0014A400 -- 100 bytes.
 *
 * A function of the boot executable at 0x0014A400; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Deletes the semaphore of a semaphore object and releases the object. Returns
 * 37 without an object, otherwise 0.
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
extern void func_00138FD8(Pool *pool, void *block, const char *file, int line, unsigned int type);
extern int func_00190D70(int semaphore);

int func_0014A400(Lock *lock)
{
    int result;

    if (lock) {
        func_00190D70(lock->semaphore);
        lock->semaphore = -1;
        func_00138FD8(D_001B7E50->pool, lock, D_00200AD0, 1197, 0);
        result = 0;
    } else {
        result = 37;
    }
    return result;
}
