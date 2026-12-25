/* New__t12ApeTFreeList1Z21ApeAnimStreamInstance -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a stream instance from the free list and constructs it by setting
 * its virtual table; returns null when the list has no object left.
 */

typedef struct ApeFreeList ApeFreeList;

typedef struct ApeAnimStreamInstance {
    char pad_00[0xC];
    const void *vtable;         /* 0xC */
} ApeAnimStreamInstance;

extern const char _vt$21ApeAnimStreamInstance[];
extern void *Alloc__11ApeFreeList(ApeFreeList *self);

ApeAnimStreamInstance *New__t12ApeTFreeList1Z21ApeAnimStreamInstance(ApeFreeList *self)
{
    ApeAnimStreamInstance *instance = Alloc__11ApeFreeList(self);

    if (instance != 0) {
        instance->vtable = _vt$21ApeAnimStreamInstance;
    }
    return instance;
}
