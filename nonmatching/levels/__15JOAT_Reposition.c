/* LEVEL11.REL 0x252520, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x252520 (36 bytes linked).
 * Recover the constructor or destructor ordering from the class's other
 * methods.
 */

/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
    unsigned char field0C;
};

extern char D_L11_29C640[];

struct Object *__15JOAT_Reposition(struct Object *self)
{
    self->field0C = 1;
    self->vtable = D_L11_29C640;
    self->field00 = 0;
    self->field04 = 0;
    return self;
}
