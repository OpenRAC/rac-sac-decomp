struct Object_4_10 {
    unsigned char reserved_0[0x64];
    int field_64;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct NinjaHideIdle {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void Begin__13NinjaHideIdle(struct NinjaHideIdle *object)
{
    struct Object_4_10 *object_2;
    struct Object_4_10 *object_1;

    object_1 = object->field_4->field_10;
    object_1->field_64 = (int) (object_1->field_64 | 0x400);
    object_2 = object->field_4->field_10;
    object_2->field_64 = (int) (object_2->field_64 | 0x20);
}
