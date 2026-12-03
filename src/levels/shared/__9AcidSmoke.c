/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
    unsigned char unknown0C[0x20];
    unsigned int field2C;
    unsigned int field30;
};

extern char D_L07_275890[];

struct Object *__9AcidSmoke(struct Object *self)
{
    self->field00 = 0;
    self->vtable = D_L07_275890;
    self->field04 = 0;
    self->field2C = 0;
    self->field30 = 0;
    return self;
}
