struct Object_4_C {
    float field_0;
    float field_4;
    float field_8;
};

struct Object_4 {
    unsigned char reserved_0[0xC];
    struct Object_4_C *field_c;
};

struct ClankPort {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

struct Operand {
    float field_0;
    float field_4;
    float field_8;
};

void SetTeleportPos__9ClankPortPC4VEC3(struct ClankPort *object, struct Operand *operand)
{
    struct Object_4_C *object_1;

    object_1 = object->field_4->field_c;
    object_1->field_0 = (float) operand->field_0;
    object_1->field_4 = (float) operand->field_4;
    object_1->field_8 = (float) operand->field_8;
}
