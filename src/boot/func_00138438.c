/* func_00138438 -- 1336 bytes.
 *
 * A function of the boot executable at 0x00138438; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Changes the size of memory allocated from a pool; without memory, allocates
 * it with func_00138058. The work is done by the callback of the pool, by
 * func_0015FE98 on its heap, or by looking for a run of free blocks, first at
 * the old place and then from the next free block on. Updates the header and
 * the totals of the pool. When nothing is free, calls the report callback with
 * a text and returns 0. As in the original, the search for free blocks tests
 * again whether the headers are kept apart, although this is already known, and
 * tests a word of the bitmap twice.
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

extern const char D_00200508[];
extern int func_0014A108(void **lock, int a1);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_00149F08(unsigned int *id);
extern int func_00186728(char *out, const char *format, ...);
extern void *func_0015FE98(void *heap, void *p, int size);
extern void *func_00153748(void *dest, const void *source, unsigned int size);
extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);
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

void *func_00138438(Pool *pool, void *p, int size, const char *file, int line, unsigned int type)
{
    BlockHeader *block = p;
    int total = size;
    int blockCount = 0;
    unsigned int owner;

    if (!block) return func_00138058(pool, size, file, line, 0, 0);
    if (!pool->lock) {
        if (func_0014A108(&pool->lock, 1)) return 0;
    }
    func_0014A258(pool->lock);
    if (!pool->separateHeaders) {
        block = (BlockHeader *)p - 1;
        total = size + sizeof(BlockHeader);
    }
    pool->used[0] -= block->size;
    pool->used[block->owner] -= block->size;
    pool->usedBlocks -= block->blockCount;
    if (pool->reallocate) {
        block = pool->reallocate(block, total, type & D_001B7E50->typeMask);
    } else if (!pool->separateHeaders) {
        block = func_0015FE98(pool->heap, block, total);
    } else {
        int first;
        blockCount = CountBlocks(total, pool->blockSize);
        func_00137E38(pool, block->firstBlock, 0, block->blockCount);
        first = FindFree(pool, block->firstBlock, block->firstBlock + blockCount, blockCount);
        if (first >= 0) {
            func_00137E38(pool, first, 1, blockCount);
            block = (BlockHeader *)(pool->memory + first * pool->blockSize);
            block->firstBlock = first;
        } else {
            first = FindFree(pool, pool->nextBlock, pool->blockCount, blockCount);
            if (first >= 0) {
                BlockHeader *moved;
                func_00137E38(pool, first, 1, blockCount);
                if (pool->separateHeaders) {
                    moved = block;
                } else {
                    moved = (BlockHeader *)(pool->memory + first * pool->blockSize);
                }
                moved->firstBlock = first;
                if (!pool->separateHeaders) func_00153748(moved + 1, block + 1, block->size);
                block = moved;
            } else {
                block = 0;
            }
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
    block->size = size;
    block->blockCount = blockCount;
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
    pool->used[0] += block->size;
    pool->used[block->owner] += block->size;
    if (pool->used[0] > pool->maxUsed) pool->maxUsed = pool->used[0];
    pool->usedBlocks += block->blockCount;
    if (pool->usedBlocks > pool->maxUsedBlocks) {
        pool->maxUsedBlocks = pool->usedBlocks;
        pool->field_12C = pool->usedBlocks * pool->blockSize;
        pool->field_130 = pool->field_12C - pool->maxUsed;
    }
    if (!pool->separateHeaders) block++;
    func_0014A2C0(pool->lock);
    return block;
}
