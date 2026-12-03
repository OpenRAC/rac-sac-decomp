/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
};

extern char D_L01_2830C0[];

struct Object *__14EffectCallback(struct Object *self)
{
    self->field00 = 0;
    self->vtable = D_L01_2830C0;
    self->field04 = 0;
    return self;
}
