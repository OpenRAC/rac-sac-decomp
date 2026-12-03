extern void MOBY_StopSound__FUi(unsigned int handle);

struct Object_58 {
    int field_0;
    unsigned char reserved_4[0x12C];
    int field_130;
};

struct Object {
    unsigned char reserved_0[0x58];
    struct Object_58 *field_58;
};

void FlamethrowerPen_Term__FP4Moby(struct Object *object)
{
    struct Object_58 *object_1;

    object_1 = object->field_58;
    object_1->field_0 = 0;
    MOBY_StopSound__FUi(object_1->field_130);
}
