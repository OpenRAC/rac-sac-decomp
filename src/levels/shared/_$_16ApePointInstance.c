/* Restore the derived virtual table before running the base destructor. */

struct Object {
    unsigned char prefix[0xC];
    const void *vtable;
};

extern unsigned char D_FE_10F1F0[];
extern void _$_6ApeObj(struct Object *self, int flags);

void _$_16ApePointInstance(struct Object *self, int flags)
{
    self->vtable = D_FE_10F1F0;
    _$_6ApeObj(self, flags);
}
