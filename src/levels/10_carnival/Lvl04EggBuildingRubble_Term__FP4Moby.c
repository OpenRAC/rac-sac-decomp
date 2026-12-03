struct Object_58_0 {
    unsigned char reserved_0[0x14];
    void **field_14;
};

struct MobyData {
    struct Object_58_0 *field_0;
    unsigned char reserved_4[0x10];
    void **field_14;
    unsigned char field_18;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
};

void Lvl04EggBuildingRubble_Term__FP4Moby(struct Moby *object)
{
    void **value_1;
    struct Object_58_0 *object_2;
    struct MobyData *object_1;

    object_1 = object->field_58;
    if (object_1->field_18 != 0) {
        value_1 = object_1->field_14;
        if (value_1 != 0) {
            *value_1 = object_1->field_0;
            object_2 = object_1->field_0;
            if (object_2 != 0) {
                object_2->field_14 = (void **) object_1->field_14;
            }
            object_1->field_14 = 0;
        }
    }
}
