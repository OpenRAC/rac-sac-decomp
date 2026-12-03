struct Object_4_C {
    unsigned char reserved_0[0x30];
    int field_30;
};

struct Object_4_10 {
    unsigned char reserved_0[0x64];
    int field_64;
};

struct Object_4 {
    unsigned char reserved_0[0xC];
    struct Object_4_C *field_c;
    struct Object_4_10 *field_10;
};

struct HenchbotGondola_GondolaJump {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void Begin__27HenchbotGondola_GondolaJump(struct HenchbotGondola_GondolaJump *object)
{
    struct Object_4_10 *object_2;
    struct Object_4 *object_1;

    object_1 = object->field_4;
    object_2 = object_1->field_10;
    object_1->field_c->field_30 = 0;
    object_2->field_64 = (int) (object_2->field_64 | 0x01000000);
}
