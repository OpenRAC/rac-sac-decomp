struct ActorData {
    unsigned char reserved[0x200];
    float field_200;
};

struct Moby {
    unsigned char reserved[0x58];
    struct ActorData *data;
};

int ClankHoverCar_IsCheckingGap__FP4Moby(const struct Moby *object)
{
    int eligible = 1;

    if (!(object->data->field_200 < 0.5f))
        eligible = 0;
    return eligible;
}
