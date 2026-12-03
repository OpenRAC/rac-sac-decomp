struct Object_4_10 {
    unsigned char reserved_0[0x264];
    int field_264;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct QwarkPostJump {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void Update__13QwarkPostJumpf(struct QwarkPostJump *object)
{
    struct Object_4_10 *object_2;
    struct Object_4_10 *object_1;

    object_1 = object->field_4->field_10;
    object_1->field_264 = (int) (object_1->field_264 | 0x20);
    object_2 = object->field_4->field_10;
    object_2->field_264 = (int) (object_2->field_264 | 2);
}
