struct Object {
    unsigned char reserved_0[0x64];
    unsigned int field_64;
    unsigned char reserved_68[0x4];
    unsigned int field_6c;
    unsigned int field_70;
};

unsigned int DogBee_Init__FP4Moby(struct Object *object)
{
    object->field_70 = 0;
    object->field_6c = 0xffffffff;
    object->field_64 = object->field_64 | 0x40;
    return 1;
}
