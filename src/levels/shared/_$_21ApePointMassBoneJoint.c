/* Reset the base virtual table and release a deleting destructor's object. */

struct Object {
    unsigned char unknown[0x30];
    const void *vtable;
};

extern char D_FE_10E500[];
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_21ApePointMassBoneJoint(struct Object *self, int flags)
{
    self->vtable = D_FE_10E500;
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
