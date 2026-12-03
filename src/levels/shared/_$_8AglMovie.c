/* Restore the derived virtual table before running the base destructor. */

struct Object {
    unsigned char prefix[0x110];
    const void *vtable;
};

extern unsigned char D_FE_10CC80[];
extern void _$_12AglMovieBase(struct Object *self, int flags);

void _$_8AglMovie(struct Object *self, int flags)
{
    self->vtable = D_FE_10CC80;
    _$_12AglMovieBase(self, flags);
}
