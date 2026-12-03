/* Restore the derived virtual table before running the base destructor. */

struct Object {
    unsigned char prefix[0xC];
    const void *vtable;
};

extern unsigned char D_FE_10E038[];
extern void _$_15AglMaterialBase(struct Object *self, int flags);

void _$_11AglMaterial(struct Object *self, int flags)
{
    self->vtable = D_FE_10E038;
    _$_15AglMaterialBase(self, flags);
}
