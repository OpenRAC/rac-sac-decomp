/* Restore the derived virtual table before running the base destructor. */

struct Object {
    unsigned char prefix[0x110];
    const void *vtable;
};

extern unsigned char D_FE_10EDC0[];
extern void _$_7ApeFile(struct Object *self, int flags);

void _$_10ApeRamFile(struct Object *self, int flags)
{
    self->vtable = D_FE_10EDC0;
    _$_7ApeFile(self, flags);
}
