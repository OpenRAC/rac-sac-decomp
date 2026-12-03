struct Object_1C {
    unsigned char reserved_0[0x64];
    int field_64;
};

struct Orbnauticus {
    unsigned char reserved_0[0x1C];
    struct Object_1C *field_1c;
};

int Active__11Orbnauticus(struct Orbnauticus *object)
{
    int value_1;
    struct Object_1C *object_1;

    object_1 = object->field_1c;
    value_1 = 0;
    if (object_1 != 0) {
        value_1 = object_1->field_64 & 1;
    }
    return value_1;
}
