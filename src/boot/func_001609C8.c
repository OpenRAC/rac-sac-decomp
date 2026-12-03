struct Object {
    unsigned char reserved_0[0x148];
    int field_148;
    unsigned char reserved_14c[0x4];
    int field_150;
};

int func_001609C8(struct Object *object)
{
    if (object->field_148 != 0) {
        object->field_150 = 1;
    }
    return 0;
}
