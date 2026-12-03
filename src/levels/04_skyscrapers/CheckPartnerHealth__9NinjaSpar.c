struct Object_C {
    unsigned char reserved_0[0xC];
    int field_c;
};

struct Object_14 {
    unsigned char reserved_0[0x64];
    int field_64;
};

struct NinjaSpar {
    unsigned char reserved_0[0xC];
    struct Object_C *field_c;
    int field_10;
    struct Object_14 *field_14;
};

int CheckPartnerHealth__9NinjaSpar(struct NinjaSpar *object)
{
    struct Object_14 *object_1;

    object_1 = object->field_14;
    if ((object_1 == 0) || ((object_1->field_64 & 0xF) != 1)) {
        object->field_c->field_c = (int) object->field_10;
        return 1;
    }
    return 0;
}
