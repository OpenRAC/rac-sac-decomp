/* Free__18ApeAnimChannelFade -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns an animation channel to the shared free list, creating the
 * list on first use.
 */

struct ApeFreeList {
    unsigned char pad_00[0x24];
    int field_24;                 /* 0x24 */
    unsigned char pad_28[0x0C];
    void *field_34;               /* 0x34 */
    const void *vtable;           /* 0x38 */
};

extern void *_18ApeAnimChannelFade$s_pAllocator;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z18ApeAnimChannelFade[];
extern unsigned char D_FE_00114300[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void Reset__8ApeLList(void *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(void *self, unsigned int size, unsigned int count, void *allocator, int flag);
extern void Delete__t12ApeTFreeList1Z18ApeAnimChannelFadeP18ApeAnimChannelFade(void *self, void *value);

static __inline__ void ApeFreeList_Construct(struct ApeFreeList *self, void *pool)
{
    self->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(self);
    Reset__8ApeLList((char *)self + 0x0C);
    Reset__8ApeLList((char *)self + 0x18);
    self->field_34 = pool;
    self->field_24 = 0;
}

void Free__18ApeAnimChannelFade(void *self)
{
    if (_18ApeAnimChannelFade$s_pAllocator == 0) {
        struct ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(0x3C, 0, 0x10);
        ApeFreeList_Construct(list, D_FE_00114300);
        list->vtable = _vt$t12ApeTFreeList1Z18ApeAnimChannelFade;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x38, 0x64, 0, 0);
        _18ApeAnimChannelFade$s_pAllocator = list;
    }
    Delete__t12ApeTFreeList1Z18ApeAnimChannelFadeP18ApeAnimChannelFade(
        _18ApeAnimChannelFade$s_pAllocator, self);
}
