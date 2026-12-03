/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
    unsigned char unknown0C[0xC];
    unsigned char field18;
    unsigned char unknown19[0x3];
    unsigned int field1C;
};

extern char D_L15_2703A0[];

struct Object *__9IceShards(struct Object *self)
{
    self->field00 = 0;
    self->vtable = D_L15_2703A0;
    self->field04 = 0;
    self->field18 = 0;
    self->field1C = 0;
    return self;
}
