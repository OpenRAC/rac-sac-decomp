/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
    unsigned char unknown0C[0x4];
    unsigned int field10;
    unsigned int field14;
};

extern char D_L01_2844B8[];

struct Object *__9ForceRope(struct Object *self)
{
    self->field00 = 0;
    self->vtable = D_L01_2844B8;
    self->field04 = 0;
    self->field10 = 0;
    self->field14 = 0;
    return self;
}
