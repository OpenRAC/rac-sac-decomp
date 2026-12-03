/* LEVEL1.REL 0x238B78, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x238B78 (36 bytes linked). Recover the
 * constructor or destructor ordering from the class's other methods.
 */

/* Initialize the object and its observed fields. */

struct Object {
    unsigned int field0;
    unsigned int field4;
    const void *field8;
    unsigned char reservedC[0x8];
    unsigned int field14;
};

extern const unsigned char D_L01_284058[];

struct Object *__18Lvl01TankAttackNew(struct Object *self)
{
    self->field14 = 0x80000000;
    self->field8 = D_L01_284058;
    self->field0 = 0;
    self->field4 = 0;
    return self;
}
