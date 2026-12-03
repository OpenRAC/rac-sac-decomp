/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
    unsigned char unknown0C[0xC];
    unsigned int field18;
    unsigned char field1C;
};

extern char D_L01_284488[];

struct Object *__8MobyGlow(struct Object *self)
{
    self->field00 = 0;
    self->vtable = D_L01_284488;
    self->field04 = 0;
    self->field18 = 0;
    self->field1C = 0;
    return self;
}
