struct Object_4_C {
    unsigned char reserved_0[0x4];
    unsigned char field_4;
    unsigned char reserved_5[0x3];
    int field_8;
};

struct Object_4_10 {
    unsigned char reserved_0[0x64];
    int field_64;
    int field_68;
};

struct Object_4 {
    unsigned char reserved_0[0xC];
    struct Object_4_C *field_c;
    struct Object_4_10 *field_10;
};

struct ArenaStun {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void End__9ArenaStun(struct ArenaStun *object)
{
    struct Object_4_10 *object_3;
    struct Object_4_C *object_2;
    struct Object_4 *object_1;

    object_1 = object->field_4;
    object_2 = object_1->field_c;
    object_3 = object_1->field_10;
    object_3->field_64 = (int) ((object_3->field_64 & ~0x40) | ((object_2->field_4 & 1) << 6));
    object_3->field_68 = (int) object_2->field_8;
}
