struct BlendState {
    float weight;
    unsigned int field_04;
};

struct Animation {
    unsigned char reserved[0x28];
    struct BlendState *blend;
};

struct SnowboardData {
    unsigned char reserved_00[0x15C];
    unsigned int animation_index;
    unsigned int field_160;
    unsigned int field_164;
    unsigned char reserved_168[4];
    unsigned int flags;
    unsigned char reserved_170[0x30];
    struct Animation *animation;
};

struct Moby {
    unsigned char reserved[0x58];
    struct SnowboardData *data;
};

void ClankSnowboard_SnapToMixedAnim__FP4Moby(struct Moby *moby)
{
    struct SnowboardData *data = moby->data;

    data->animation_index = 0x11;
    data->field_160 = 0;
    data->flags |= 2;
    data->field_164 = 0;
    data->animation->blend->weight = 1.0f;
    data->animation->blend->field_04 = 0;
}
