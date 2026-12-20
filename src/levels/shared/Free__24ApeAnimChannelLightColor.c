/* Free__24ApeAnimChannelLightColor -- 192 bytes.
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

extern void *_24ApeAnimChannelLightColor$s_pAllocator;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z24ApeAnimChannelLightColor[];
extern unsigned char D_FE_001144B8[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void Reset__8ApeLList(void *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(void *self, unsigned int size, unsigned int count, void *allocator, int flag);
extern void Delete__t12ApeTFreeList1Z24ApeAnimChannelLightColorP24ApeAnimChannelLightColor(void *self, void *value);

static inline void ApeFreeList_ctor(struct ApeFreeList *list, void *pool)
{
    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(list);
    Reset__8ApeLList((char *)list + 0x0C);
    Reset__8ApeLList((char *)list + 0x18);
    list->field_34 = pool;
    list->field_24 = 0;
}

void Free__24ApeAnimChannelLightColor(void *self)
{
    if (_24ApeAnimChannelLightColor$s_pAllocator == 0) {
        struct ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(0x3C, 0, 0x10);
        ApeFreeList_ctor(list, D_FE_001144B8);

        list->vtable = _vt$t12ApeTFreeList1Z24ApeAnimChannelLightColor;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x54, 0x64, 0, 0);
        _24ApeAnimChannelLightColor$s_pAllocator = list;
    }
    Delete__t12ApeTFreeList1Z24ApeAnimChannelLightColorP24ApeAnimChannelLightColor(
        _24ApeAnimChannelLightColor$s_pAllocator, self);
}
