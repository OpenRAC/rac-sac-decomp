struct MobyData {
    unsigned char reserved_0[0xAC];
    unsigned int field_ac;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
    unsigned char reserved_5c[0x14];
    float field_70;
};

void SwarmManager_ActivateBees__FP4Moby(struct Moby *object)
{
    float value_1;
    struct MobyData *object_1;

    object_1 = object->field_58;
    if ((unsigned int) object_1->field_ac < 7U) {
        value_1 = object->field_70 + 1.0f;
        object->field_70 = value_1;
        if (value_1 > 12.0f) {
            object_1->field_ac = (unsigned int) (object_1->field_ac + 1);
            object->field_70 = 0.0f;
        }
    }
}
