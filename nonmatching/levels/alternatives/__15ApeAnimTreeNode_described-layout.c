/* FE.REL 0x0E76A0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0E76B0 (112 bytes linked). Recover the
 * constructor or destructor ordering from the class's other methods.
 */

/* Initialize the object and its observed fields. */

struct Object {
    unsigned int field0;
    unsigned int field4;
    unsigned int field8;
    unsigned int fieldC;
    unsigned short field10;
    unsigned short field12;
    unsigned int field14;
    unsigned short field18;
    unsigned char reserved1A[0x2];
    unsigned int field1C;
    unsigned int field20;
    const void *field24;
};

extern const unsigned char D_FE_10EB60[];
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(void *, unsigned int, void *, int);

struct Object *__15ApeAnimTreeNode(struct Object *self)
{
    self->field24 = D_FE_10EB60;
    self->field0 = 0;
    self->field4 = 0;
    self->field8 = 0;
    self->fieldC = 0;
    self->field18 = 4;
    self->field10 = 0;
    self->field12 = 0;
    self->field14 = 0;
    self->field1C = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(((unsigned char *)self + 0xC), 0, 0, 0);
    self->field20 = 0;
    return self;
}
