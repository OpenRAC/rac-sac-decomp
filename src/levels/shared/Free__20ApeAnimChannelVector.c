/* Free__20ApeAnimChannelVector -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns an animation channel to the shared free list, creating the list on
 * first use with the configured number of elements, or 400 when none is set.
 * Adapted from rac-sac-decomp src/levels/shared/Free__24ApeAnimChannelLightColor.c.
 */

typedef struct ApeLList {
    void *head;             /* 0x0 */
    void *tail;             /* 0x4 */
    int count;              /* 0x8 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList used;          /* 0x00 */
    ApeLList free;          /* 0x0C */
    ApeLList blocks;        /* 0x18 */
    void *field_24;         /* 0x24 */
    char pad_28[0xC];
    const char *name;       /* 0x34 */
    const void *vtable;     /* 0x38 */
} ApeFreeList;

extern ApeFreeList *_20ApeAnimChannelVector$s_pAllocator;
extern short D_FE_002253DE;
extern const char D_FE_00114358[];
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z20ApeAnimChannelVector[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self,
    unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern void Delete__t12ApeTFreeList1Z20ApeAnimChannelVectorP20ApeAnimChannelVector(
    ApeFreeList *self, void *channel);

static __inline__ void ConstructFreeList(ApeFreeList *list, const char *name)
{
    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->field_24 = 0;
}

void Free__20ApeAnimChannelVector(void *self)
{
    if (_20ApeAnimChannelVector$s_pAllocator == 0) {
        int count = D_FE_002253DE ? (D_FE_002253DE > 0 ? D_FE_002253DE : 0) : 400;
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 0x10);

        ConstructFreeList(list, D_FE_00114358);
        list->vtable = _vt$t12ApeTFreeList1Z20ApeAnimChannelVector;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x50, count, 0, 0);
        _20ApeAnimChannelVector$s_pAllocator = list;
    }
    Delete__t12ApeTFreeList1Z20ApeAnimChannelVectorP20ApeAnimChannelVector(_20ApeAnimChannelVector$s_pAllocator, self);
}
