/* GetAllocator__t14ApeTMemClassFL2Z14ApeSkeletonDefUi64 -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the free list that skeleton definitions are allocated from, creating it on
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

/* The function's static s_pAllocator (retail name
 * _Q2t14ApeTMemClassFL2Z14ApeSkeletonDefUi64_55GetAllocator__t14ApeTMemClassFL2Z14ApeSkeletonDefUi64.0$s_pAllocator,
 * not a C identifier). */
extern ApeFreeList *D_FE_00256998;

extern const char D_FE_001343F0[];
extern const char _vt$11ApeFreeList[];
extern const char _vt$t12ApeTFreeList1Z14ApeSkeletonDef[];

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

ApeFreeList *GetAllocator__t14ApeTMemClassFL2Z14ApeSkeletonDefUi64(void)
{
    if (D_FE_00256998 == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 0x10);

        ApeFreeList_ctor(list, D_FE_001343F0);
        list->vtable = _vt$t12ApeTFreeList1Z14ApeSkeletonDef;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xC, 64, 0, 0);
        D_FE_00256998 = list;
    }
    return D_FE_00256998;
}
