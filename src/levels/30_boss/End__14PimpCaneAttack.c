struct Object_4_10_58 {
    unsigned char reserved_0[0xD8];
    int field_d8;
};

struct Object_4_10 {
    unsigned char reserved_0[0x58];
    struct Object_4_10_58 *field_58;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct PimpCaneAttack {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void End__14PimpCaneAttack(struct PimpCaneAttack *object)
{
    struct Object_4_10_58 *object_1;

    object_1 = object->field_4->field_10->field_58;
    object_1->field_d8 = (int) (object_1->field_d8 + 1);
}
