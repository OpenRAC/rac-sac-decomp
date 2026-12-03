struct InitializedData {
    unsigned int field_00;
    unsigned char reserved_04[4];
    unsigned int field_08;
    unsigned char reserved_0c[4];
    unsigned int field_10;
    unsigned int field_14;
    unsigned char reserved_18[0x18];
    int field_30;
    unsigned char reserved_34[0xC];
    float field_40;
    float field_44;
    unsigned char reserved_48[4];
    const void *vtable;
};

extern unsigned char D_00202E70[];

struct InitializedData *func_001726D0(struct InitializedData *object)
{
    object->vtable = D_00202E70;
    object->field_30 = -1;
    object->field_44 = 100.0f;
    object->field_40 = 1000000.0f;
    object->field_14 = 0;
    object->field_00 = 0;
    object->field_10 = 0;
    object->field_08 = 0;
    return object;
}
