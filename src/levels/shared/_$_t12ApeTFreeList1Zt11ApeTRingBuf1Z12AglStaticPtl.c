/* Tear down the specialized and base free-list views before freeing storage. */

struct ApeFreeList {
    unsigned char prefix[0x38];
    const void *vtable;
};

extern unsigned char D_FE_10E2C0[];
extern unsigned char D_FE_10EEC8[];
extern void Destroy__11ApeFreeList(struct ApeFreeList *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);

void _$_t12ApeTFreeList1Zt11ApeTRingBuf1Z12AglStaticPtl(struct ApeFreeList *self, int flags)
{
    self->vtable = D_FE_10E2C0;
    Destroy__11ApeFreeList(self);
    self->vtable = D_FE_10EEC8;
    Destroy__11ApeFreeList(self);
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
