/* func_00138B80 -- 96 bytes.
 *
 * A function of the boot executable at 0x00138B80; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets up an empty pool: the default callbacks, no lock, no heap, and all
 * owner totals 0. Returns the pool.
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

extern void *func_00138B20(int size, unsigned int type);
extern void *func_00138B40(void *p, int size, unsigned int type);
extern void func_00138B60(void *p, unsigned int type);

Pool *func_00138B80(Pool *self)
{
    int i;

    self->allocate = func_00138B20;
    self->reallocate = func_00138B40;
    self->release = func_00138B60;
    self->lock = 0;
    for (i = 0; i < 32; i++) {
        self->used[i] = 0;
        self->owners[i] = 0;
    }
    self->otherUsed = 0;
    self->maxOtherUsed = 0;
    self->heap = 0;
    return self;
}
