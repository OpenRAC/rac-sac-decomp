struct Object {
    unsigned char reserved_0[0x4];
    int field_4;
    unsigned char reserved_8[0x10];
    int field_18;
    unsigned char reserved_1c[0x4];
    float field_20;
    int field_24;
    unsigned char reserved_28[0x28];
    int field_50;
    int field_54;
};

int ICONMENU_EndAddingMenuItems__FP9tICONMENU(struct Object *object)
{
    object->field_50 = 1;
    object->field_4 = (int) object->field_54;
    object->field_24 = 0;
    object->field_20 = (float) (object->field_18 + 0x20);
    return 1;
}
