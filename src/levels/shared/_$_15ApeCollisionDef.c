/* Restore the derived virtual table before running the base destructor. */

struct Object {
    unsigned char prefix[0xC];
    const void *vtable;
};

extern unsigned char D_FE_10F468[];
extern void _$_11ApeIDefBase(struct Object *self, int flags);

void _$_15ApeCollisionDef(struct Object *self, int flags)
{
    self->vtable = D_FE_10F468;
    _$_11ApeIDefBase(self, flags);
}
