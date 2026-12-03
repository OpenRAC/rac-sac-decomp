/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
};

extern char D_L15_271820[];

struct Object *__11Orbnauticus(struct Object *self)
{
    self->field00 = 0;
    self->vtable = D_L15_271820;
    self->field04 = 0;
    return self;
}
