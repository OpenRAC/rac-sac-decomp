/* LEVEL11.REL 0x252520, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x252520 (36 bytes linked). Recover the
 * constructor or destructor ordering from the class's other methods.
 */

/* Initialize the object and its observed fields. */

struct Object {
    unsigned int field0;
    unsigned int field4;
    const void *field8;
    unsigned char fieldC;
};

extern const unsigned char D_L11_29C640[];

struct Object *__15JOAT_Reposition(struct Object *self)
{
    self->fieldC = 1;
    self->field8 = D_L11_29C640;
    self->field0 = 0;
    self->field4 = 0;
    return self;
}
