/* Grow__12ApeArrayBaseUi -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resizes the storage of an array for the requested number of elements; growth is by
 * sixteen elements or more. An array without storage is created with sixteen. The number
 * of elements in use only counts for the choice between shrinking and growing, not for
 * the new size. The storage pointer, tested at the start, is tested again before the copy.
 * The second function is the exit handler that destroys the shared list of bin maps.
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

extern ApeArrayBase D_FE_00226FD8;
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArrayBase *self, unsigned int capacity,
    ApeAllocator *allocator, int clear);
extern void Destroy__12ApeArrayBase(ApeArrayBase *self);
extern void *memcpy(void *dst, const void *src, unsigned int size);

static __inline__ void *AllocBlock(ApeAllocator *allocator, unsigned int size)
{
    return allocator->vtable->alloc.func(
        (char *)allocator + allocator->vtable->alloc.delta, size, 1, 0x10);
}

static __inline__ void FreeBlock(ApeAllocator *allocator, void *block, unsigned int size)
{
    allocator->vtable->free.func(
        (char *)allocator + allocator->vtable->free.delta, block, size);
}

void Grow__12ApeArrayBaseUi(ApeArrayBase *self, unsigned int capacity)
{
    unsigned int oldSize;
    unsigned int newSize;
    void *items;

    if (self->items == 0) {
        Create__12ApeArrayBaseUiP12ApeAllocatorb(self, 16, 0, 0);
        return;
    }
    oldSize = self->size;
    newSize = capacity * self->itemSize;
    capacity = self->count < capacity ? capacity : self->count;
    if (capacity < self->capacity) {
        items = AllocBlock(self->allocator, newSize);
        if (self->items != 0) {
            memcpy(items, self->items, newSize);
            FreeBlock(self->allocator, self->items, oldSize);
        }
    } else {
        unsigned int minSize = oldSize + self->itemSize * 16;

        newSize = minSize < newSize ? newSize : minSize;
        items = AllocBlock(self->allocator, newSize);
        if (self->items != 0) {
            memcpy(items, self->items, oldSize);
            FreeBlock(self->allocator, self->items, oldSize);
        }
    }
    self->items = items;
    self->capacity = (unsigned short)newSize / self->itemSize;
    self->size = newSize;
}

void func_FE_09AEE8(void)
{
    Destroy__12ApeArrayBase(&D_FE_00226FD8);
}
