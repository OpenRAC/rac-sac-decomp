/* Initialize the object and its observed fields. */

struct Object {
    unsigned char field0;
    unsigned char field1;
    unsigned char reserved2[0x2];
    const void *field4;
    unsigned char field8;
    unsigned char reserved9[0x3];
    unsigned int fieldC;
    const void *field10;
    unsigned char field14;
    unsigned char reserved15[0x3];
    unsigned int field18;
};

extern const unsigned char D_FE_10DBC8[];
extern const unsigned char D_FE_10E398[];
extern const unsigned char D_FE_12B820[];
extern unsigned int GenerateHash32__7ApeHashPCc(void *);

struct Object *__15AglPostProcBlur(struct Object *self)
{
    unsigned int result0;

    self->field0 = 0;
    self->field1 = 0;
    self->field8 = 0;
    self->field18 = 0;
    self->field10 = D_FE_10DBC8;
    self->field14 = 4;
    self->field4 = D_FE_12B820;
    result0 = GenerateHash32__7ApeHashPCc(D_FE_12B820);
    self->fieldC = result0;
    self->field10 = D_FE_10E398;
    return self;
}
