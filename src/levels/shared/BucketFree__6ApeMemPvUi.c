/* BucketFree__6ApeMemPvUi -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a block to the first bucket whose blocks are large enough for its
 * size and updates the waste counters. Blocks that fit no bucket go back to
 * the default pool.
 */
typedef struct ApeAllocatorVtable {
    char pad_00[0x20];
    short freeDelta;                        /* 0x20 */
    short freeIndex;                        /* 0x22 */
    void (*free)(void *self, void *ptr);    /* 0x24 */
} ApeAllocatorVtable;

typedef struct ApeAllocator {
    char pad_00[0x38];
    ApeAllocatorVtable *vtable;             /* 0x38 */
} ApeAllocator;

typedef struct ApeMemBucket {
    unsigned int blockSize;                 /* 0x00 */
    int unk_04;                             /* 0x04 */
    ApeAllocator *allocator;                /* 0x08 */
    int waste;                              /* 0x0C */
    char pad_10[0x40];
} ApeMemBucket;

typedef struct ApeMemBucketStats {
    int waste;
} ApeMemBucketStats;

extern ApeMemBucket D_FE_00109DA8[9];
extern ApeMemBucketStats D_FE_0010A078;

extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);

void BucketFree__6ApeMemPvUi(void *ptr, unsigned int size)
{
    ApeMemBucket *bucket = D_FE_00109DA8;
    unsigned int i = 9;

    while (i--) {
        if (bucket->blockSize >= size) {
            unsigned int waste = bucket->blockSize - size;
            ApeAllocator *allocator;

            D_FE_0010A078.waste -= waste;
            bucket->waste -= waste;
            allocator = bucket->allocator;
            allocator->vtable->free((char *)allocator + allocator->vtable->freeDelta, ptr);
            return;
        }
        bucket++;
    }
    _Free__6ApeMemPv10ApeMemPool(ptr, 0);
}
