/* func_00138E28 -- 216 bytes.
 *
 * A function of the boot executable at 0x00138E28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes a pool: frees the bitmap when the pool made one, sets the sizes and
 * totals to 0, puts the default callbacks back and deletes the lock.
 */

typedef struct Pool {
    unsigned char *bitmap;        /* 0x000 */
    char *memory;                 /* 0x004 */
    int separateHeaders;          /* 0x008 */
    int size;                     /* 0x00C */
    int blockCount;               /* 0x010 */
    int usedBlocks;               /* 0x014 */
    int maxUsedBlocks;            /* 0x018 */
    int used[33];                 /* 0x01C */
    unsigned int owners[32];      /* 0x0A0 */
    unsigned int maxUsed;         /* 0x120 */
    unsigned int maxOtherUsed;    /* 0x124 */
    unsigned int otherUsed;       /* 0x128 */
    int field_12C;                /* 0x12C */
    int field_130;                /* 0x130 */
    int nextBlock;                /* 0x134 */
    void *(*allocate)(int size, unsigned int type);               /* 0x138 */
    void *(*reallocate)(void *p, int size, unsigned int type);    /* 0x13C */
    void (*release)(void *p, unsigned int type);                  /* 0x140 */
    void *heap;                   /* 0x144 */
    void *lock;                   /* 0x148 */
    int blockSize;                /* 0x14C */
} Pool;

typedef struct Globals {
    int unk_00;
    Pool *pool;    /* 0x04 */
} Globals;

extern Globals *D_001B7E50;

extern const char D_002004F0[];
extern void func_00138FD8(Pool *pool, void *p, const char *file, int line, unsigned int type);
extern void *func_00138B20(int size, unsigned int type);
extern void *func_00138B40(void *p, int size, unsigned int type);
extern void func_00138B60(void *p, unsigned int type);
extern int func_0014A1E8(void *lock);

void func_00138E28(Pool *pool)
{
    int i;

    if (pool->separateHeaders) {
        if (pool->bitmap) func_00138FD8(D_001B7E50->pool, pool->bitmap, D_002004F0, 325, 0);
    }
    pool->bitmap = 0;
    pool->memory = 0;
    pool->size = 0;
    pool->blockCount = 0;
    pool->usedBlocks = 0;
    pool->maxUsedBlocks = 0;
    pool->maxUsed = 0;
    for (i = 0; i < 32; i++) {
        pool->used[i] = 0;
        pool->owners[i] = 0;
    }
    pool->separateHeaders = 0;
    pool->allocate = func_00138B20;
    pool->reallocate = func_00138B40;
    pool->release = func_00138B60;
    if (pool->lock) {
        func_0014A1E8(pool->lock);
        pool->lock = 0;
    }
}
