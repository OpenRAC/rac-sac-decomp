/* _$_11ApeFreeList -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the free-list view: sets the free-list vtable, tears the
 * list down, and frees the storage when the low flag bit is set.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_t12ApeTFreeList1Z10AglTexture.c.
 */

struct ApeFreeList {
    unsigned char prefix[0x38];   /* 0x00 */
    const void *vtable;           /* 0x38 */
};

extern unsigned char _vt$11ApeFreeList[];
extern void Destroy__11ApeFreeList(struct ApeFreeList *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);

void _$_11ApeFreeList(struct ApeFreeList *self, int flags)
{
    self->vtable = _vt$11ApeFreeList;
    Destroy__11ApeFreeList(self);
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
