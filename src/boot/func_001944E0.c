struct Object {
    unsigned char reserved_0[0x10];
    int field_10;
    unsigned char reserved_14[0x4];
    int field_18;
};

void func_001944E0(struct Object *object)
{
    object->field_18 = 0;
    object->field_10 = (int) (object->field_10 & 0xFFFFFFFE);
}
