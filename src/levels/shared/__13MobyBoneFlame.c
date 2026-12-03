/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
    unsigned char unknown0C[0x1C];
    unsigned int field28;
    unsigned int field2C;
};

extern char D_L07_272A20[];

struct Object *__13MobyBoneFlame(struct Object *self)
{
    self->field00 = 0;
    self->vtable = D_L07_272A20;
    self->field04 = 0;
    self->field28 = 0;
    self->field2C = 0;
    return self;
}
