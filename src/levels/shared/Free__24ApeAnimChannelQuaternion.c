/* Free__24ApeAnimChannelQuaternion -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns a quaternion channel to the shared free list, creating the list on
 * first use with the configured number of channels, or 400 by default.
 * The function table of the base list is stored first and then overwritten with the
 * one of the channel list, as in the retail code.
 */

typedef struct ApeFreeList {
    char pad_00[0x24];
    int field_24;                   /* 0x24 */
    char pad_28[0x0C];
    const char *name;               /* 0x34 */
    const void *vtable;             /* 0x38 */
} ApeFreeList;

extern ApeFreeList *_24ApeAnimChannelQuaternion$s_pAllocator;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z24ApeAnimChannelQuaternion[];
extern const char D_FE_00114518[];
extern short D_FE_002253E0;         /* configured channel count */

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void Reset__8ApeLList(void *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(void *self, unsigned int size, unsigned int count, void *allocator, int flag);
extern void Delete__t12ApeTFreeList1Z24ApeAnimChannelQuaternionP24ApeAnimChannelQuaternion(void *self, void *value);

static __inline__ void ApeFreeList_ctor(ApeFreeList *list, const char *name)
{
    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(list);
    Reset__8ApeLList((char *)list + 0x0C);
    Reset__8ApeLList((char *)list + 0x18);
    list->name = name;
    list->field_24 = 0;
}

void Free__24ApeAnimChannelQuaternion(void *self)
{
    if (_24ApeAnimChannelQuaternion$s_pAllocator == 0) {
        int count;
        ApeFreeList *list;

        if (D_FE_002253E0 != 0) {
            count = D_FE_002253E0 > 0 ? D_FE_002253E0 : 0;
        } else {
            count = 400;
        }
        list = _Alloc__6ApeMemUi10ApeMemPooli(0x3C, 0, 0x10);
        ApeFreeList_ctor(list, D_FE_00114518);
        list->vtable = _vt$t12ApeTFreeList1Z24ApeAnimChannelQuaternion;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x50, count, 0, 0);
        _24ApeAnimChannelQuaternion$s_pAllocator = list;
    }
    Delete__t12ApeTFreeList1Z24ApeAnimChannelQuaternionP24ApeAnimChannelQuaternion(
        _24ApeAnimChannelQuaternion$s_pAllocator, self);
}
