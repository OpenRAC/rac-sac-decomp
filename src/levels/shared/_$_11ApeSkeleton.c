/* _$_11ApeSkeleton -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the skeleton: releases its data block, then, when
 * invoked as a deleting destructor, hands the object back to the class
 * allocator through its vtable.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_14ApeSkeletonDef.c.
 */

typedef struct VtEntry {
    short delta;
    short index;
    void (*fn)(void *self, void *object);
} VtEntry;

typedef struct Allocator {
    char pad_00[0x38];
    VtEntry *vtable;          /* 0x38 */
} Allocator;

typedef struct ApeSkeleton {
    char pad_00[0x24];
    void *data;               /* 0x24 */
    unsigned int size;        /* 0x28 */
} ApeSkeleton;

extern void BucketFree__6ApeMemPvUi(void *p, unsigned int size);
extern Allocator *GetAllocator__t14ApeTMemClassFL2Z11ApeSkeletonUi128(void);

void _$_11ApeSkeleton(ApeSkeleton *self, int flags)
{
    if (self->data) {
        BucketFree__6ApeMemPvUi(self->data, self->size);
        self->data = 0;
    }
    if (flags & 1) {
        Allocator *alloc = GetAllocator__t14ApeTMemClassFL2Z11ApeSkeletonUi128();

        alloc->vtable[4].fn((char *)alloc + alloc->vtable[4].delta, self);
    }
}
