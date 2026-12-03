/* FE.REL 0x0E7498, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0E74A8 (120 bytes linked). Recover the
 * constructor or destructor ordering from the class's other methods.
 */

/* Initialize the object and its observed fields. */

struct Object {
    unsigned int field0;
    unsigned int field4;
    unsigned char reserved8[0x4];
    unsigned char fieldC;
    unsigned char fieldD;
    unsigned char reservedE[0x2];
    unsigned int field10;
    unsigned short field14;
    unsigned short field16;
    unsigned int field18;
    unsigned short field1C;
    unsigned char reserved1E[0x2];
    unsigned int field20;
    unsigned int field24;
    unsigned int field28;
    const void *field2C;
};

extern const unsigned char D_FE_10EBF0[];
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(void *, unsigned int, void *, int);

struct Object *__14ApeAnimChannel(struct Object *self)
{
    self->field2C = D_FE_10EBF0;
    self->field0 = 0;
    self->field4 = 0;
    self->fieldC = 0;
    self->fieldD = 0;
    self->field10 = 0;
    self->field1C = 4;
    self->field14 = 0;
    self->field16 = 0;
    self->field18 = 0;
    self->field20 = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(((unsigned char *)self + 0x10), 0, 0, 0);
    self->field24 = 0;
    self->field28 = 0;
    return self;
}
