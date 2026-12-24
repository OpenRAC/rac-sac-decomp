/* func_00137E38 -- 544 bytes.
 *
 * A function of the boot executable at 0x00137E38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Marks a run of blocks of a pool as used or free in its bitmap: single bits
 * up to a multiple of 32, whole bytes with func_001848AC, then the remaining
 * bits. Afterwards moves the position where the next search for a free block
 * starts.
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

extern void *func_001848AC(void *dest, int value, unsigned int size);
extern int func_00138F00(Pool *pool, int first, int end, int count);

void func_00137E38(Pool *pool, int first, int used, int count)
{
    int left = count;
    int byte = first / 8;
    int bit = first & 7;
    int partial = 0;

    if (first & 31) {
        partial = 32 - (first & 31);
        if (count < partial) partial = count;
    }
    while (partial) {
        if (used) {
            pool->bitmap[byte] |= 1 << bit;
        } else {
            pool->bitmap[byte] &= ~(1 << bit);
        }
        bit++;
        if (bit >= 8) {
            bit = 0;
            byte++;
        }
        partial--;
        left--;
    }
    partial = left / 8;
    if (partial) {
        func_001848AC(pool->bitmap + byte, used ? 0xFF : 0, partial);
        byte += partial;
        left -= partial * 8;
    }
    partial = left & 31;
    while (partial) {
        if (used) {
            pool->bitmap[byte] |= 1 << bit;
        } else {
            pool->bitmap[byte] &= ~(1 << bit);
        }
        bit++;
        if (bit >= 8) {
            bit = 0;
            byte++;
        }
        partial--;
    }
    if (used) {
        if (first == pool->nextBlock) pool->nextBlock = first + count;
        byte = pool->nextBlock / 8;
        bit = pool->nextBlock & 7;
        if ((pool->bitmap[byte] >> bit) & 1) {
            pool->nextBlock = func_00138F00(pool, pool->nextBlock, pool->blockCount, 1);
        }
    } else if (first < pool->nextBlock) {
        pool->nextBlock = first;
    }
}
