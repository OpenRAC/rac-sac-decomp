struct MobyData {
    unsigned char reserved_0[0xC];
    int *field_c;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyData *field_58;
};

int VehicleObstacle_IsTree__FPC4Moby(struct Moby *object)
{
    int value_1;
    int value_2;

    value_1 = *object->field_58->field_c;
    value_2 = 0;
    if ((value_1 == 0x9031DC52) || (value_1 == 0x09388DE8)) {
        value_2 = 1;
    }
    return value_2;
}
