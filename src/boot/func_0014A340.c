/* func_0014A340 -- 192 bytes.
 *
 * A function of the boot executable at 0x0014A340; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates a semaphore object with the count 0 and the limit 0xFFFF. Stores the
 * object, or 0 if the semaphore could not be created. Returns 37 without a place
 * for the result or without memory, otherwise 0.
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
extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void func_00138FD8(Pool *pool, void *block, const char *file, int line, unsigned int type);
extern int func_00190D60(SemaParam *param);

int func_0014A340(Lock **result)
{
    Lock *lock;

    if (!result) return 37;
    lock = func_00138058(D_001B7E50->pool, sizeof(Lock), D_00200AD0, 1146, 0, 0);
    if (!lock) return 37;
    lock->param.max_count = 0xFFFF;
    lock->param.init_count = 0;
    lock->semaphore = func_00190D60(&lock->param);
    if (lock->semaphore >= 0) {
        *result = lock;
    } else {
        func_00138FD8(D_001B7E50->pool, lock, D_00200AD0, 1164, 0);
        *result = 0;
    }
    return 0;
}
