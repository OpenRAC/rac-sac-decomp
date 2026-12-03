/* Initialize the fields written by this default constructor. */

struct Object {
    float field00;
    unsigned char field04;
    unsigned char unknown05[0x3];
    const void *vtable;
    unsigned int field0C;
    unsigned int field10;
    unsigned int field14;
};

extern char D_FE_10E590[];

struct Object *__28ApePointMassLengthConstraint(struct Object *self)
{
    self->field04 = 1;
    self->field00 = 1.0f;
    self->vtable = D_FE_10E590;
    self->field0C = 0;
    self->field10 = 0;
    self->field14 = 0;
    return self;
}
