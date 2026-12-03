struct Object_4_C {
    unsigned char reserved_0[0x4];
    unsigned char field_4;
};

struct Object_4_10 {
    unsigned char reserved_0[0x64];
    unsigned int field_64;
};

struct Object_4 {
    unsigned char reserved_0[0xC];
    struct Object_4_C *field_c;
    struct Object_4_10 *field_10;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void Begin__11ArenaPorked(struct Object *object)
{
    struct Object_4_10 *object_1;
    struct Object_4_C *object_2;

    object_1 = object->field_4->field_10;

    object_2 = object->field_4->field_c;

    object_1->field_64 = object_1->field_64 | 0x420;
    object_2->field_4 = 0;
    return;
}
