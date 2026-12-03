extern float D_L04_28AC38;

struct Object_4_10 {
    unsigned char reserved_0[0x34];
    float field_34;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void End__14NinjaClimbRoof(struct Object *object)
{
    struct Object_4_10 *object_1;

    object_1 = object->field_4->field_10;
    if (fabsf(object_1->field_34 - D_L04_28AC38) > 0.05f) {
        object_1->field_34 = (float) (D_L04_28AC38 + 2.67f);
    }
}
