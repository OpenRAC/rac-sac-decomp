/* __11ApeFreeListUiUiP12ApeAllocator -- 144 bytes. FE.REL 0x0EA4E0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x58; 4 of 36 words differ.
 * Everything matches except the store of the default data pointer. Retail
 * emits it before the second and later argument moves for the final Create
 * call, while the attempt delays it until after the argument setup. This is
 * purely instruction scheduling of one store.
 *
 * Constructor for the free list. It installs the vtable, resets three
 * embedded linked lists, clears one counter field, stores a default data
 * pointer, calls the storage Create routine with the flag set to 1, and
 * returns this.
 *
 * Reopen with the default-pointer assignment moved after the counter clear
 * (the reverse of the current source order), or when a sibling
 * constructor's matched source shows how the compiler orders a trailing
 * field store before a call's argument moves.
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
extern struct ApeFreeList *Create__11ApeFreeListUiUiP12ApeAllocatorb(struct ApeFreeList *self,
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
