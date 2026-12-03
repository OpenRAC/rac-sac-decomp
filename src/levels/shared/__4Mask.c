/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
    unsigned char unknown0C[0x40];
    unsigned char field4C;
};

extern char D_L01_283A90[];

struct Object *__4Mask(struct Object *self)
{
    self->field00 = 0;
    self->vtable = D_L01_283A90;
    self->field04 = 0;
    self->field4C = 0;
    return self;
}
