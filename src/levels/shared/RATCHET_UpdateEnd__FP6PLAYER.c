struct PlayerMoby {
    unsigned char reserved_0[0x64];
    int field_64;
};

struct Object_3B4 {
    unsigned char reserved_0[0x64];
    int field_64;
};

struct Object_3B8 {
    unsigned char reserved_0[0x64];
    int field_64;
};

struct Object_B90 {
    unsigned char reserved_0[0x64];
    int field_64;
};

struct Object_B94 {
    unsigned char reserved_0[0x64];
    int field_64;
};

struct Player {
    unsigned char reserved_0[0x260];
    struct PlayerMoby *field_260;
    unsigned char reserved_264[0x150];
    struct Object_3B4 *field_3b4;
    struct Object_3B8 *field_3b8;
    unsigned char reserved_3bc[0x6D4];
    signed char field_a90;
    unsigned char reserved_a91[0xFF];
    struct Object_B90 *field_b90;
    struct Object_B94 *field_b94;
};

void RATCHET_UpdateEnd__FP6PLAYER(struct Player *object)
{
    int value_1;
    struct Object_3B4 *object_1;
    struct Object_3B8 *object_2;
    struct Object_B90 *object_3;
    struct Object_B94 *object_4;

    object_1 = object->field_3b4;
    value_1 = ((int) object->field_260->field_64 >> 0x16) & 1;
    if (object_1 != 0) {
        object_1->field_64 = (int) ((object_1->field_64 & 0xFFBFFFFF) | (value_1 << 0x16));
    }
    object_2 = object->field_3b8;
    if (object_2 != 0) {
        object_2->field_64 = (int) ((object_2->field_64 & 0xFFBFFFFF) | (value_1 << 0x16));
    }
    object_3 = object->field_b90;
    if (object_3 != 0) {
        object_3->field_64 = (int) ((object_3->field_64 & 0xFFBFFFFF) | (value_1 << 0x16));
    }
    object_4 = object->field_b94;
    if (object_4 != 0) {
        object_4->field_64 = (int) ((object_4->field_64 & 0xFFBFFFFF) | (value_1 << 0x16));
    }
    object->field_a90 = 0;
}
