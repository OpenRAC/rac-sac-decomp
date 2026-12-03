struct Object_4_10_58 {
    unsigned char reserved_0[0x60];
    float field_60;
};

struct Object_4_10 {
    unsigned char reserved_0[0x34];
    float field_34;
    unsigned char reserved_38[0x20];
    struct Object_4_10_58 *field_58;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct ArenaGBEnterTable {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void End__17ArenaGBEnterTable(struct ArenaGBEnterTable *object)
{
    struct Object_4_10 *object_1;

    object_1 = object->field_4->field_10;
    object_1->field_58->field_60 = (float) (object_1->field_34 - 0.5f);
}
