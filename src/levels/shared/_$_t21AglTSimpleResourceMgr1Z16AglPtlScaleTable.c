/* Set the resource manager's virtual table and honor the deleting flag. */

struct ResourceManager {
    unsigned char prefix[4];
    const void *vtable;
};

extern unsigned char D_FE_10E1F8[];
extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);

void _$_t21AglTSimpleResourceMgr1Z16AglPtlScaleTable(struct ResourceManager *self,
                                              int flags)
{
    self->vtable = D_FE_10E1F8;
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
