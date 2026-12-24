/* func_00138058 -- 988 bytes.
 *
 * A function of the boot executable at 0x00138058; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates memory from a pool. The memory comes from the callback of the
 * pool, from its heap with func_0015F2A8, or from a run of free blocks. Fills
 * in the header of the block, updates the totals of the pool and of the owner
 * reported by func_00149F08, and clears the memory on request. When nothing is
 * free, calls the report callback with a text and returns 0. As in the
 * original, the search for free blocks tests again whether the headers are
 * kept apart, and the memory pointer is tested before clearing, although both
 * are already known. The search also tests a word of the bitmap twice.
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
    char pad_08[0x18];
    void (*report)(int a0, int a1, const char *text, int size);    /* 0x20 */
    unsigned int typeMask;    /* 0x24 */
} Globals;

extern Globals *D_001B7E50;

extern const char D_002004F0[];
extern const char D_00200508[];
extern int func_0014A108(void **lock, int a1);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_00149F08(unsigned int *id);
extern int func_00186728(char *out, const char *format, ...);
extern void *func_0015F2A8(void *heap, int size);
extern void *func_001848AC(void *dest, int value, unsigned int size);
extern void func_00137E38(Pool *pool, int first, int used, int count);

static __inline__ int CountBlocks(int size, int blockSize)
{
    int last = size - 1;
    return (last + blockSize) / blockSize;
}

static __inline__ int FindFree(Pool *pool, int first, int end, int count)
{
    int mask = 1 << (first & 7);
    int byte = first >> 3;
    int found = 0;

    while (found < count && first < end && first < pool->blockCount) {
        if ((pool->bitmap[byte] & mask) || (!(first & 31) && *(unsigned int *)(pool->bitmap + byte) == 0xFFFFFFFF)) {
            found = 0;
        } else {
            found++;
        }
        if (!(first & 31) && *(unsigned int *)(pool->bitmap + byte) == 0xFFFFFFFF) {
            byte += 4;
            first += 32;
        } else {
            first++;
            if (first & 7) {
                mask <<= 1;
            } else {
                mask = 1;
                byte++;
            }
        }
    }
    first -= count;
    return found == count ? first : -1;
}

void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear)
{
    BlockHeader *block = 0;
    int blockCount = 0;
    int total;
    unsigned int owner;

    if (!pool->lock) {
        if (func_0014A108(&pool->lock, 1)) return 0;
    }
    func_0014A258(pool->lock);
    if (pool->separateHeaders) {
        total = size;
    } else {
        total = size + sizeof(BlockHeader);
    }
    if (pool->allocate) {
        type &= D_001B7E50->typeMask;
        block = pool->allocate(total, type);
    } else if (!pool->separateHeaders) {
        block = func_0015F2A8(pool->heap, total);
    } else {
        int first;
        blockCount = CountBlocks(total, pool->blockSize);
        first = FindFree(pool, pool->nextBlock, pool->blockCount, blockCount);
        if (first >= 0) {
            func_00137E38(pool, first, 1, blockCount);
            if (pool->separateHeaders) {
                block = func_00138058(D_001B7E50->pool, sizeof(BlockHeader), D_002004F0, 674, 0, 0);
            } else {
                block = (BlockHeader *)(pool->memory + first * pool->blockSize);
            }
            block->firstBlock = first;
        }
    }
    if (!block) {
        func_0014A2C0(pool->lock);
        if (D_001B7E50->report) {
            char text[256];
            func_00186728(text, D_00200508, file, line);
            D_001B7E50->report(0, 1, text, size);
        }
        return 0;
    }
    block->blockCount = blockCount;
    block->size = size;
    {
        unsigned int id = 0;
        func_00149F08(&id);
        for (owner = 1; owner < 32; owner++) {
            if (id == pool->owners[owner]) break;
            if (!pool->owners[owner]) {
                pool->owners[owner] = id;
                pool->used[owner] = 0;
                break;
            }
        }
    }
    block->owner = owner;
    if (type & 0x400000) {
        pool->otherUsed += block->size;
        if (pool->otherUsed > pool->maxOtherUsed) pool->maxOtherUsed = pool->otherUsed;
    } else {
        pool->used[0] += block->size;
        pool->used[block->owner] += block->size;
        if (pool->used[0] > pool->maxUsed) pool->maxUsed = pool->used[0];
    }
    pool->usedBlocks += block->blockCount;
    if (pool->usedBlocks > pool->maxUsedBlocks) {
        pool->maxUsedBlocks = pool->usedBlocks;
        pool->field_12C = pool->usedBlocks * pool->blockSize;
        pool->field_130 = pool->field_12C - pool->maxUsed;
    }
    if (!pool->separateHeaders) {
        block++;
        if (clear && block) func_001848AC(block, 0, size);
    }
    func_0014A2C0(pool->lock);
    return block;
}
