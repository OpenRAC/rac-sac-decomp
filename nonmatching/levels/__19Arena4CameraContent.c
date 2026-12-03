/* LEVEL21.REL 0x25A810, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x25A83A (140 bytes linked). Recover the
 * constructor or destructor ordering from the class's other methods.
 */

/* Initialize the object and its observed fields. */

struct Object {
    unsigned char reserved0[0x4];
    const void *field4;
    unsigned char reserved8[0x4];
    unsigned int fieldC;
    unsigned char reserved10[0x174];
    unsigned int field184;
    unsigned int field188;
    const void *field18C;
    unsigned int field190;
    unsigned int field194;
    const void *field198;
    unsigned char reserved19C[0x8];
    unsigned int field1A4;
    unsigned int field1A8;
    const void *field1AC;
    unsigned int field1B0;
    unsigned int field1B4;
    const void *field1B8;
};

extern const unsigned char D_L21_2A8490[];
extern const unsigned char D_L21_2A8510[];
extern const unsigned char D_L21_2A8590[];
extern const unsigned char D_L21_2A8610[];
extern const unsigned char D_L21_2A86C8[];
extern const unsigned char D_L21_2A8AA8[];
extern void * __12StateMachine(void *);

struct Object *__19Arena4CameraContent(struct Object *self)
{
    self->fieldC = 0;
    self->field4 = D_L21_2A8AA8;
    __12StateMachine(((unsigned char *)self + 0x170));
    self->field18C = D_L21_2A86C8;
    self->field184 = 0;
    self->field18C = D_L21_2A8610;
    self->field188 = 0;
    self->field198 = D_L21_2A86C8;
    self->field190 = 0;
    self->field198 = D_L21_2A8590;
    self->field194 = 0;
    self->field1AC = D_L21_2A86C8;
    self->field1A4 = 0;
    self->field1AC = D_L21_2A8510;
    self->field1A8 = 0;
    self->field1B8 = D_L21_2A86C8;
    self->field1B0 = 0;
    self->field1B8 = D_L21_2A8490;
    self->field1B4 = 0;
    return self;
}
