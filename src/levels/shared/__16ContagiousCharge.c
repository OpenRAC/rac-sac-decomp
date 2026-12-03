/* Initialize the base state and install the class virtual table. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
    unsigned char unknown[0xC];
    unsigned int field;
};

extern char D_L01_2843C8[];

struct Object *__16ContagiousCharge(struct Object *self)
{
    self->field00 = 0;
    self->field04 = 0;
    self->vtable = D_L01_2843C8;
    self->field = 0;
    return self;
}
