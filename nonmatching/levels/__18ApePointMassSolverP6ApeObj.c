/* FE.REL 0x099078, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x099078 (88 bytes linked). Recover the
 * constructor or destructor ordering from the class's other methods.
 */

/* Initialize the object and its observed fields. */

struct Object {
    const void *field0;
    unsigned int field4;
    unsigned short field8;
    unsigned short fieldA;
    unsigned int fieldC;
    unsigned short field10;
    unsigned char reserved12[0x2];
    unsigned int field14;
    unsigned int field18;
    unsigned short field1C;
    unsigned short field1E;
    unsigned int field20;
    unsigned short field24;
    unsigned char reserved26[0x2];
    unsigned int field28;
    unsigned int field2C;
    unsigned short field30;
    unsigned short field32;
    unsigned int field34;
    unsigned short field38;
    unsigned char reserved3A[0x2];
    unsigned int field3C;
};


struct Object *__18ApePointMassSolverP6ApeObj(struct Object *self, void *value1)
{
    self->field0 = value1;
    self->field4 = 0;
    self->field10 = 4;
    self->field8 = 0;
    self->fieldA = 0;
    self->fieldC = 0;
    self->field14 = 0;
    self->field18 = 0;
    self->field24 = 4;
    self->field1C = 0;
    self->field1E = 0;
    self->field20 = 0;
    self->field28 = 0;
    self->field2C = 0;
    self->field38 = 4;
    self->field30 = 0;
    self->field32 = 0;
    self->field34 = 0;
    self->field3C = 0;
    return self;
}
