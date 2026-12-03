struct Object_4_10 {
    unsigned char reserved_0[0x30];
    float field_30;
    unsigned char reserved_34[0x4];
    float field_38;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct Object_10 {
    float field_0;
    float field_4;
};

struct HenchbotGoToTarget {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
    unsigned char reserved_8[0x8];
    struct Object_10 *field_10;
};

int GetChaseStatus__18HenchbotGoToTarget(struct HenchbotGoToTarget *object)
{
    struct Object_4_10 *object_2;
    struct Object_10 *object_1;

    object_1 = object->field_10;
    object_2 = object->field_4->field_10;
    if ((fabsf(object_2->field_30 - object_1->field_0) > 0.3f) || (fabsf(object_2->field_38 - object_1->field_4) > 0.3f)) {
        return 1;
    }
    return 2;
}
