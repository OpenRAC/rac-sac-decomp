/* func_00138F00 -- 216 bytes.
 *
 * A function of the boot executable at 0x00138F00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Searches the bitmap of a pool for a run of free blocks between two block
 * numbers. Returns the first block of the run, or -1 when there is none. Words
 * with every bit set are skipped at once; as in the original, such a word is
 * tested twice.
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

int func_00138F00(Pool *pool, int first, int end, int count)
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
