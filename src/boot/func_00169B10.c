struct Object {
    unsigned char reserved_0[0x184];
    int field_184;
    unsigned char reserved_188[0x14];
    int field_19c;
    int field_1a0;
};

int func_00169B10(struct Object *object, int argument_2)
{
    object->field_1a0 = argument_2;
    object->field_19c = 0;
    object->field_184 = (int) (object->field_184 & 0xFFFFFFFD);
    return 0;
}
