/* FE.REL 0x003BC8, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x003BE8 (52 bytes linked). Recover the
 * constructor or destructor ordering from the class's other methods.
 */

/* Initialize the object and its observed fields. */

struct Object {
    unsigned char field0;
    unsigned char reserved1[0xFF];
    unsigned int field100;
    unsigned int field104;
    float field108;
    float field10C;
    const void *field110;
};

extern const unsigned char D_FE_10CC98[];

struct Object *__12AglMovieBase(struct Object *self)
{
    self->field110 = D_FE_10CC98;
    self->field104 = 2;
    self->field10C = 1.0f;
    self->field100 = 0;
    self->field108 = 1.0f;
    self->field0 = 0;
    return self;
}
