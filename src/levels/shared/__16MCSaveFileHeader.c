/* Initialize the fields written by this default constructor. */

struct Object {
    unsigned int field00;
    unsigned char unknown04[0x24];
    unsigned int field28;
    unsigned char unknown2C[0x24];
    unsigned int field50;
    unsigned char unknown54[0x24];
    unsigned int field78;
    unsigned char unknown7C[0x24];
    unsigned int fieldA0;
    unsigned int fieldA4;
    unsigned int fieldA8;
};

struct Object *__16MCSaveFileHeader(struct Object *self)
{
    self->field00 = 0x4AF3DD83;
    self->fieldA4 = 1;
    self->fieldA8 = 0xF3046C35;
    self->field28 = 0;
    self->field50 = 0;
    self->field78 = 0;
    self->fieldA0 = 0;
    return self;
}
