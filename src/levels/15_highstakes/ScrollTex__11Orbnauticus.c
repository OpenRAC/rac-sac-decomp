struct Object_C {
    unsigned char reserved_0[0x8];
    float field_8;
    float field_c;
};

struct Orbnauticus {
    unsigned char reserved_0[0xC];
    struct Object_C *field_c;
    float field_10;
    float field_14;
};

void ScrollTex__11Orbnauticus(struct Orbnauticus *object)
{
    struct Object_C *object_1;

    object_1 = object->field_c;
    object->field_10 = (float) (object->field_10 + object_1->field_8);
    object->field_14 = (float) (object->field_14 + object_1->field_c);
}
