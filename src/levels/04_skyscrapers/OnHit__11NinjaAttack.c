struct Object_4_C {
    unsigned char reserved_0[0xC];
    float field_c;
    signed char field_10;
};

struct Object_4 {
    unsigned char reserved_0[0xC];
    struct Object_4_C *field_c;
};

struct NinjaAttack {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void OnHit__11NinjaAttack(struct NinjaAttack *object)
{
    struct Object_4_C *object_1;

    object_1 = object->field_4->field_c;
    if (object_1->field_c <= 0.0f) {
        object_1->field_10 = 1;
    }
}
