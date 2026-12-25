/* Free__21ApeAnimStreamInstancePv -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a stream instance to the shared free list, creating the list on
 * first use with the configured number of elements, or 1000 when none is set.
 * The base class table stored first in a new list is overwritten by the table of
 * the derived class.
 */

struct ApeFreeList {
    unsigned char pad_00[0x24];
    int field_24;                   /* 0x24 */
    unsigned char pad_28[0x0C];
    const char *name;               /* 0x34 */
    const void *vtable;             /* 0x38 */
};

extern struct ApeFreeList *_21ApeAnimStreamInstance$s_pAllocator;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z21ApeAnimStreamInstance[];
extern short D_FE_002253DA;
extern char D_FE_001206D8[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(void *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(struct ApeFreeList *self,
    unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern void Delete__t12ApeTFreeList1Z21ApeAnimStreamInstanceP21ApeAnimStreamInstance(
    struct ApeFreeList *self, void *element);

static __inline__ void ConstructFreeList(struct ApeFreeList *list, const char *name)
{
    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(list);
    Reset__8ApeLList((char *)list + 0x0C);
    Reset__8ApeLList((char *)list + 0x18);
    list->name = name;
    list->field_24 = 0;
}

void Free__21ApeAnimStreamInstancePv(void *self, void *element)
{
    if (_21ApeAnimStreamInstance$s_pAllocator == 0) {
        int count = D_FE_002253DA ? (D_FE_002253DA < 1 ? 0 : D_FE_002253DA) : 1000;
        struct ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(0x3C, 0, 0x10);

        ConstructFreeList(list, D_FE_001206D8);
        list->vtable = _vt$t12ApeTFreeList1Z21ApeAnimStreamInstance;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x10, count, 0, 0);
        _21ApeAnimStreamInstance$s_pAllocator = list;
    }
    Delete__t12ApeTFreeList1Z21ApeAnimStreamInstanceP21ApeAnimStreamInstance(
        _21ApeAnimStreamInstance$s_pAllocator, element);
}
