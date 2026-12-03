struct Object {
    unsigned char reserved_0[0x64];
    unsigned int field_64;
    unsigned int field_68;
};

unsigned int Zzz_Init__FP4Moby(struct Object *object)
{
    object->field_68 = 0xffffffff;
    object->field_64 = object->field_64 | 0x40;
    return 1;
}
