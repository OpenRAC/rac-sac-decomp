struct Object_58 {
    unsigned char reserved_0[0x21C];
    unsigned int field_21c;
};

struct Object {
    unsigned char reserved_0[0x58];
    struct Object_58 *field_58;
};

struct Input {
    unsigned char reserved_0[0x24];
    int field_24;
    unsigned int field_28;
};

unsigned int GadgetBot_AnimEventCB__FP4MobyP13GDE_AnimEvent(struct Object *object, struct Input *input)
{
    struct Object_58 *object_1;

    object_1 = object->field_58;

    if (input->field_24 == 0x5f660cb5) {
        if ((input->field_28 & 1) != 0) {
            object_1->field_21c = object_1->field_21c | 2;
            return 1;
        }
        if ((input->field_28 & 2) != 0) {
            object_1->field_21c = object_1->field_21c | 4;
            return 1;
        }
    }
    return 0;
}
