struct ActorData {
    unsigned char reserved[0x1F8];
    float field_1f8;
};

struct Moby {
    unsigned char reserved[0x58];
    struct ActorData *data;
};

int ClankHoverCar_IsSpinningOut__FP4Moby(const struct Moby *object)
{
    int eligible = 1;

    if (!(object->data->field_1f8 > 0.0f))
        eligible = 0;
    return eligible;
}
