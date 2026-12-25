/* func_00138BE0 -- 244 bytes.
 *
 * A function of the boot executable at 0x00138BE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts a pool on a memory area with a heap made by func_0015FD90. The area
 * is moved up to a multiple of 256 and its size cut down to a multiple of the
 * last argument. Returns 43 when the area is missing or empty or the heap
 * cannot be made, otherwise the result of creating the lock. The call of
 * func_0015FD90 passes a third argument, 0, which that function does not use.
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

extern void func_00138E28(Pool *pool);
extern int func_0014A108(void **lock, int a1);
extern void *func_0015FD90(void *memory, int size, int a2);

int func_00138BE0(Pool *pool, void *memory, int size, int alignment)
{
    void *start = memory;
    int i;

    if (!memory) return 43;
    if (!size) return 43;
    func_00138E28(pool);
    memory = (void *)(((unsigned int)memory + 255) & ~255);
    size -= (char *)memory - (char *)start;
    size &= ~(alignment - 1);
    pool->heap = func_0015FD90(memory, size, 0);
    if (!pool->heap) return 43;
    pool->usedBlocks = 0;
    pool->maxUsedBlocks = 0;
    pool->maxUsed = 0;
    pool->maxOtherUsed = 0;
    pool->field_12C = 0;
    pool->field_130 = 0;
    pool->nextBlock = 0;
    pool->otherUsed = 0;
    for (i = 0; i < 32; i++) {
        pool->used[i] = 0;
        pool->owners[i] = 0;
    }
    return func_0014A108(&pool->lock, 1);
}
