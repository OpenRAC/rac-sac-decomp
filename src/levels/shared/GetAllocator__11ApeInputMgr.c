/* GetAllocator__11ApeInputMgr -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the free list that input devices are allocated from, creating it on
 * first use.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Free__24ApeAnimChannelLightColor.c.
 */

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];                      /* 0x00 */
    void *field_24;                         /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const void *vtable;                     /* 0x38 */
} ApeFreeList;

extern ApeFreeList *D_FE_00248058;
extern const char D_FE_00130508[];
extern const char _vt$11ApeFreeList[];
extern const char _vt$t12ApeTFreeList1Z14ApeInputDevice[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);

static __inline__ void ApeFreeList_ctor(ApeFreeList *self, const char *name)
{
    self->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&self->lists[0]);
    Reset__8ApeLList(&self->lists[1]);
    Reset__8ApeLList(&self->lists[2]);
    self->name = name;
    self->field_24 = 0;
}

ApeFreeList *GetAllocator__11ApeInputMgr(void)
{
    if (D_FE_00248058 == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 0x10);

        ApeFreeList_ctor(list, D_FE_00130508);
        list->vtable = _vt$t12ApeTFreeList1Z14ApeInputDevice;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xA4, 4, 0, 0);
        D_FE_00248058 = list;
    }
    return D_FE_00248058;
}
