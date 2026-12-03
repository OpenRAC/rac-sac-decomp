/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
    unsigned char field0C;
    unsigned char unknown0D[0x3];
    unsigned int field10;
};

extern char D_L11_29C5C0[];

struct Object *__9CardShoot(struct Object *self)
{
    self->field00 = 0;
    self->vtable = D_L11_29C5C0;
    self->field04 = 0;
    self->field10 = 0;
    self->field0C = 0;
    return self;
}
