/* Create__12ApeArrayBaseUiP12ApeAllocatorb -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up an empty array with room for the given number of elements, taking its
 * storage from the given allocator or, without one, from the bucket allocator.
 */

typedef struct ApeAllocator ApeAllocator;

typedef struct {
    short delta;
    short index;
    void *(*func)(void *self, unsigned int size, int clear, unsigned int alignment);
} AllocEntry;

typedef struct {
    short delta;
    short index;
    void (*func)(void *self, void *block, unsigned int size);
} FreeEntry;

typedef struct {
    char pad_00[0x08];
    AllocEntry alloc;               /* 0x08 */
    char pad_10[0x08];
    FreeEntry free;                 /* 0x18 */
} AllocatorVtable;

struct ApeAllocator {
    AllocatorVtable *vtable;        /* 0x00 */
};

typedef struct {
    void *items;                    /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    unsigned int size : 30;         /* 0x08 */
    unsigned int clear : 1;
    unsigned short itemSize;        /* 0x0C */
    ApeAllocator *allocator;        /* 0x10 */
} ApeArrayBase;

extern ApeAllocator *GetBucketAllocator__12ApeAllocator(void);

static __inline__ void *AllocBlock(ApeAllocator *allocator, unsigned int size)
{
    return allocator->vtable->alloc.func(
        (char *)allocator + allocator->vtable->alloc.delta, size, 1, 0x10);
}

void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArrayBase *self, unsigned int capacity,
    ApeAllocator *allocator, int clear)
{
    self->capacity = capacity;
    self->size = self->itemSize * self->capacity;
    self->allocator = allocator ? allocator : GetBucketAllocator__12ApeAllocator();
    if (capacity != 0)
        self->items = AllocBlock(self->allocator, self->size);
    else
        self->items = 0;
    self->count = 0;
    self->clear = clear;
}
