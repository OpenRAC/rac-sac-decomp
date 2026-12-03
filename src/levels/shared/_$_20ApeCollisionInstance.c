/* Restore the derived virtual table before running the base destructor. */

struct Object {
    unsigned char prefix[0xC];
    const void *vtable;
};

extern unsigned char D_FE_10F2C0[];
extern void _$_10ApeBaseObj(struct Object *self, int flags);

void _$_20ApeCollisionInstance(struct Object *self, int flags)
{
    self->vtable = D_FE_10F2C0;
    _$_10ApeBaseObj(self, flags);
}
