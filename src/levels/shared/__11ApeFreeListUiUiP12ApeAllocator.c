/* __11ApeFreeListUiUiP12ApeAllocator -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a free list: resets its three linked lists, gives it the default name and creates its storage.
 */

struct ApeLList {
    unsigned int link0;
    unsigned int link1;
    unsigned int link2;
};

struct ApeFreeList {
    struct ApeLList list00;     /* 0x00 */
    struct ApeLList list0C;     /* 0x0C */
    struct ApeLList list18;     /* 0x18 */
    unsigned int field24;       /* 0x24 */
    unsigned char pad_28[0xC];  /* 0x28 */
    const void *field34;        /* 0x34 */
    const void *vtable;         /* 0x38 */
};

extern char _vt$11ApeFreeList[];
extern char D_FE_0012E6E0[];
extern void Reset__8ApeLList(struct ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(struct ApeFreeList *self,
                                                                     unsigned int a, unsigned int b,
                                                                     void *allocator, int flag);

struct ApeFreeList *__11ApeFreeListUiUiP12ApeAllocator(struct ApeFreeList *self, unsigned int a,
                                                       unsigned int b, void *allocator)
{
    self->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&self->list00);
    Reset__8ApeLList(&self->list0C);
    Reset__8ApeLList(&self->list18);
    self->field34 = D_FE_0012E6E0;
    self->field24 = 0;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(self, a, b, allocator, 1);
    return self;
}
