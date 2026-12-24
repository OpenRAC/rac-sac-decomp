/* func_00138FD8 -- 344 bytes.
 *
 * A function of the boot executable at 0x00138FD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives a block of memory back to its pool. Creates the lock of the pool when
 * there is none and holds it meanwhile. Takes the size of the block off the
 * counters of the pool, then releases the block with the callback of the pool,
 * with func_0015F620 or with func_00137E38. When the headers are kept apart,
 * the header itself is given back to the global pool afterwards. Otherwise it
 * lies directly in front of the address passed in. The third and fourth
 * arguments, which callers fill in, are not used.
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

typedef struct BlockHeader {
    int size;          /* 0x00 */
    int blockCount;    /* 0x04 */
    int firstBlock;    /* 0x08 */
    int owner;         /* 0x0C */
} BlockHeader;

typedef struct Globals {
    int unk_00;
    Pool *pool;    /* 0x04 */
    char pad_08[0x1C];
    unsigned int typeMask;    /* 0x24 */
} Globals;

extern Globals *D_001B7E50;
extern const char D_002004F0[];

extern int func_0014A108(void **lock, int a1);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern void func_0015F620(void *heap, void *p);
extern void func_00137E38(Pool *pool, int first, int used, int count);

void func_00138FD8(Pool *pool, void *p, const char *file, int line, unsigned int type)
{
    BlockHeader *block = p;

    if (!pool->lock) {
        if (func_0014A108(&pool->lock, 1)) return;
    }
    func_0014A258(pool->lock);
    if (!pool->separateHeaders) block = block - 1;
    if (type & 0x400000) {
        pool->otherUsed -= block->size;
    } else {
        pool->used[0] -= block->size;
        pool->used[block->owner] -= block->size;
    }
    pool->usedBlocks -= block->blockCount;
    block->owner = 0;
    if (pool->release) {
        pool->release(block, type & D_001B7E50->typeMask);
    } else if (!pool->separateHeaders) {
        func_0015F620(pool->heap, block);
    } else {
        func_00137E38(pool, block->firstBlock, 0, block->blockCount);
    }
    func_0014A2C0(pool->lock);
    if (pool->separateHeaders) {
        func_00138FD8(D_001B7E50->pool, block, D_002004F0, 839, 0);
    }
}
