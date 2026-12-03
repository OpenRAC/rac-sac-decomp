struct Object_4_10 {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct BoltThief_LookAround {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
    unsigned char reserved_8[0x8];
    float field_10;
};

void Timestep__20BoltThief_LookAroundf(struct BoltThief_LookAround *object, float argument_2)
{
    if ((unsigned int) (object->field_4->field_10->field_45 - 1) < 2U) {
        object->field_10 = (float) (object->field_10 + argument_2);
    }
}
