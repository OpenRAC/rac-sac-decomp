/* GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglSimplePtlUi256 -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the free list that ring buffers of simple particles are allocated from, creating it on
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
 * _Q2t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglSimplePtlUi256_70GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglSimplePtlUi256.0$s_pAllocator,
 * not a C identifier). */
extern ApeFreeList *D_FE_002567D8;

extern const char D_FE_00129358[];
extern const char _vt$11ApeFreeList[];
extern const char _vt$t12ApeTFreeList1Zt11ApeTRingBuf1Z12AglSimplePtl[];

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

ApeFreeList *GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglSimplePtlUi256(void)
{
    if (D_FE_002567D8 == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 0x10);

        ApeFreeList_ctor(list, D_FE_00129358);
        list->vtable = _vt$t12ApeTFreeList1Zt11ApeTRingBuf1Z12AglSimplePtl;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x1C, 256, 0, 0);
        D_FE_002567D8 = list;
    }
    return D_FE_002567D8;
}
