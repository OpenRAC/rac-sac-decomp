struct Object_10 {
    unsigned char reserved_0[0x64];
    int field_64;
};

struct StealthTakeDown {
    unsigned char reserved_0[0x10];
    struct Object_10 *field_10;
};

void Timestep__15StealthTakeDownf(struct StealthTakeDown *object)
{
    struct Object_10 *object_1;

    object_1 = object->field_10;
    if ((object_1 != 0) && ((object_1->field_64 & 7) != 1)) {
        object->field_10 = 0;
    }
}
