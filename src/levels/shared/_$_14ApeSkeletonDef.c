/* _$_14ApeSkeletonDef -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the definition's data block, then, when invoked as a deleting
 * destructor, hands the object back to the class allocator.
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

typedef struct ApeSkeletonDef {
    char pad_00[0x8];
    void *data;               /* 0x08 */
} ApeSkeletonDef;

extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);
extern Allocator *GetAllocator__t14ApeTMemClassFL2Z14ApeSkeletonDefUi64(void);

void _$_14ApeSkeletonDef(ApeSkeletonDef *self, int flags)
{
    if (self->data) {
        _Free__6ApeMemPv10ApeMemPool(self->data, 0);
        self->data = 0;
    }
    if (flags & 1) {
        Allocator *alloc = GetAllocator__t14ApeTMemClassFL2Z14ApeSkeletonDefUi64();

        alloc->vtable[4].fn((char *)alloc + alloc->vtable[4].delta, self);
    }
}
