/* Initialize the object and its observed fields. */

struct Object {
    unsigned char reserved0[0x110];
    const void *field110;
    unsigned int field114;
};

extern const unsigned char D_FE_10CC80[];
extern void * __12AglMovieBase(void *);

struct Object *__8AglMovie(struct Object *self)
{
    __12AglMovieBase(self);
    self->field114 = 0;
    self->field110 = D_FE_10CC80;
    return self;
}
