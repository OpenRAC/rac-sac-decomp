/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
};

extern char D_L03_2AF6E8[];

struct Object *__13DeathSparkles(struct Object *self)
{
    self->field00 = 0;
    self->vtable = D_L03_2AF6E8;
    self->field04 = 0;
    return self;
}
