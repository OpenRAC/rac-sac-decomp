/* LEVEL1.REL 0x238B78, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x238B78 (36 bytes linked).
 * Recover the constructor or destructor ordering from the class's other
 * methods.
 */

/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
    unsigned char unknown0C[0x8];
    unsigned int field14;
};

extern char D_L01_284058[];

struct Object *__18Lvl01TankAttackNew(struct Object *self)
{
    self->field14 = 0x80000000;
    self->vtable = D_L01_284058;
    self->field00 = 0;
    self->field04 = 0;
    return self;
}
