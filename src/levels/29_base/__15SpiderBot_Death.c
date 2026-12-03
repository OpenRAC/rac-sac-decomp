/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned int field04;
    const void *vtable;
    unsigned char unknown0C[0x4];
    unsigned char field10;
    unsigned char field11;
};

extern char D_L29_296B80[];

struct Object *__15SpiderBot_Death(struct Object *self)
{
    self->field00 = 0;
    self->vtable = D_L29_296B80;
    self->field04 = 0;
    self->field10 = 0;
    self->field11 = 0;
    return self;
}
