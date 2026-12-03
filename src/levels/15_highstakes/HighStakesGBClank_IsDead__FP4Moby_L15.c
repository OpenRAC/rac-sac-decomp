struct ActorData {
    unsigned char reserved[0x4];
    float field_4;
};

struct Moby {
    unsigned char reserved[0x58];
    struct ActorData *data;
};

int HighStakesGBClank_IsDead__FP4Moby(const struct Moby *object)
{
    int eligible = 1;

    if (!(object->data->field_4 < 0.0f))
        eligible = 0;
    return eligible;
}
