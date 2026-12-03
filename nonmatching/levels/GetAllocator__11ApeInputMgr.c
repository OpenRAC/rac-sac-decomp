/* FE.REL 0x0A3A10, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0A3A14.
 * The explicit relocation diagnostic linked 164 bytes for a 172-byte body.
 * Recover the original free-list construction sequence.
 */

/* Create the input allocator on first use. */

struct ApeLList {
    unsigned char fields[12];
};

struct ApeFreeList {
    struct ApeLList lists[3];
    void *field24;
    unsigned char unknown[0xC];
    const void *field34;
    const void *vtable;
};

struct ApeAllocator;

extern struct ApeFreeList *D_FE_248058;
extern unsigned char D_FE_10EEC8[];
extern unsigned char D_FE_130508[];
extern unsigned char D_FE_10ED10[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(struct ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(
    struct ApeFreeList *self, unsigned int elementSize, unsigned int count,
    struct ApeAllocator *allocator, int clear);

struct ApeFreeList *GetAllocator__11ApeInputMgr(void)
{
    if (!D_FE_248058) {
        struct ApeFreeList *pool = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*pool), 0, 16);

        pool->vtable = D_FE_10EEC8;
        Reset__8ApeLList(&pool->lists[0]);
        Reset__8ApeLList(&pool->lists[1]);
        Reset__8ApeLList(&pool->lists[2]);
        pool->field34 = D_FE_130508;
        pool->field24 = 0;
        pool->vtable = D_FE_10ED10;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(pool, 0xA4, 4, 0, 0);
        D_FE_248058 = pool;
    }
    return D_FE_248058;
}
