extern void MOBY_StopSound__FUi(unsigned int handle);

struct Object_58_0 {
    unsigned char reserved_0[0x14];
    void **field_14;
};

struct Object_58 {
    struct Object_58_0 *field_0;
    unsigned char reserved_4[0x10];
    void **field_14;
    unsigned char reserved_18[0x50];
    int field_68;
};

struct Object {
    unsigned char reserved_0[0x58];
    struct Object_58 *field_58;
};

void HenchbotDynamite_Term__FP4Moby(struct Object *object)
{
    void **value_1;
    struct Object_58_0 *object_2;
    struct Object_58 *object_1;

    object_1 = object->field_58;
    value_1 = object_1->field_14;
    if (value_1 != 0) {
        *value_1 = object_1->field_0;
        object_2 = object_1->field_0;
        if (object_2 != 0) {
            object_2->field_14 = (void **) object_1->field_14;
        }
        object_1->field_14 = 0;
    }
    MOBY_StopSound__FUi(object_1->field_68);
}
