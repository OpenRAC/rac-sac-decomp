/* Set the resource manager's virtual table and honor the deleting flag. */

struct ResourceManager {
    unsigned char prefix[4];
    const void *vtable;
};

extern unsigned char D_FE_10E198[];
extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);

void _$_t21AglTSimpleResourceMgr1Z17AglPtlConstrainer(struct ResourceManager *self,
                                              int flags)
{
    self->vtable = D_FE_10E198;
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
