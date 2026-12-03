struct InitializedData {
    unsigned char reserved[0x104];
    unsigned int field_104;
    unsigned int field_108;
    unsigned int field_10c;
    unsigned int field_110;
    unsigned int field_114;
    unsigned int field_118;
    unsigned int field_11c;
    unsigned int field_120;
    const void *vtable;
};

extern unsigned char D_002017C0[];

struct InitializedData *func_0015CDD8(struct InitializedData *object)
{
    object->field_104 = 0;
    object->vtable = D_002017C0;
    object->field_108 = 0;
    object->field_110 = 0;
    object->field_10c = 0;
    object->field_114 = 0;
    object->field_118 = 0;
    object->field_120 = 0;
    object->field_11c = 0;
    return object;
}
