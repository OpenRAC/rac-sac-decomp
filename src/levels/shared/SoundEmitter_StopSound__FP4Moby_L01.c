extern void MOBY_StopSound__FUi(unsigned int handle);

struct Object_58 {
    unsigned char reserved_0[0x8];
    int field_8;
};

struct Object {
    unsigned char reserved_0[0x58];
    struct Object_58 *field_58;
};

void SoundEmitter_StopSound__FP4Moby(struct Object *object)
{
    int value_1;
    struct Object_58 *object_1;

    object_1 = object->field_58;
    value_1 = object_1->field_8;
    if (value_1 != 0) {
        MOBY_StopSound__FUi(value_1);
    }
    object_1->field_8 = 0;
}
