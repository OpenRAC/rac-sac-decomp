struct Object_4_10 {
    unsigned char reserved_0[0x64];
    int field_64;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct Drone_Fire {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void End__10Drone_Fire(struct Drone_Fire *object)
{
    struct Object_4_10 *object_1;

    object_1 = object->field_4->field_10;
    object_1->field_64 = (int) (object_1->field_64 | 0x40000);
}
