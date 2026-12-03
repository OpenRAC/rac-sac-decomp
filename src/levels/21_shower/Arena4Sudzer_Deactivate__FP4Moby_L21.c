extern void MOBY_StopSound__FUi(unsigned int handle);

struct Object_58 {
    unsigned char reserved_0[0x54];
    int field_54;
};

struct Object {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
    unsigned char reserved_46[0x12];
    struct Object_58 *field_58;
};

void Arena4Sudzer_Deactivate__FP4Moby(struct Object *object)
{
    if (object->field_45 == 1) {
        MOBY_StopSound__FUi(object->field_58->field_54);
    }
    object->field_45 = 2U;
}
