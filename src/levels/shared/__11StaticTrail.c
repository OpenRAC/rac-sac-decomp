/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
    unsigned char field0C;
};

extern char D_L19_290C18[];

struct Object *__11StaticTrail(struct Object *self)
{
    self->field00 = 0;
    self->vtable = D_L19_290C18;
    self->field04 = 0;
    self->field0C = 0;
    return self;
}
