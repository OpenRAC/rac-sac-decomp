/* func_00138CD8 -- 332 bytes.
 *
 * A function of the boot executable at 0x00138CD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts a pool of equal blocks whose headers are kept apart from the memory.
 * The number of blocks is cut down to a multiple of 4; the bitmap comes from
 * the global pool. Returns 43 when the size is 0 or there is no memory for the
 * bitmap, otherwise the result of creating the lock.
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
extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void func_00137E38(Pool *pool, int first, int used, int count);
extern void func_00138E28(Pool *pool);
extern int func_0014A108(void **lock, int a1);

static __inline__ int CountBlocks(int size, int blockSize)
{
    int last = size - 1;
    return (last + blockSize) / blockSize;
}

int func_00138CD8(Pool *pool, void *memory, int size, int blockSize)
{
    int i;

    if (!size) return 43;
    func_00138E28(pool);
    pool->blockSize = blockSize;
    pool->blockCount = CountBlocks(size, blockSize);
    pool->blockCount &= 0xFFFFFFFC;
    pool->size = pool->blockCount * blockSize;
    pool->bitmap = func_00138058(D_001B7E50->pool, (pool->blockCount + 7) / 8, D_002004F0, 268, 0, 0);
    if (!pool->bitmap) return 43;
    pool->memory = memory;
    func_00137E38(pool, 0, 0, pool->blockCount);
    pool->separateHeaders = 1;
    pool->usedBlocks = 0;
    pool->maxUsedBlocks = 0;
    pool->maxUsed = 0;
    pool->field_12C = 0;
    pool->field_130 = 0;
    pool->nextBlock = 0;
    for (i = 0; i < 32; i++) {
        pool->used[i] = 0;
        pool->owners[i] = 0;
    }
    pool->allocate = 0;
    pool->reallocate = 0;
    pool->release = 0;
    return func_0014A108(&pool->lock, 0);
}
