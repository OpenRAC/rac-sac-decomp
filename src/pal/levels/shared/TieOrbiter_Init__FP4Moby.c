struct TieLink;

struct OrbitConfig {
    unsigned char reserved_00[8];
    float field_08;
    float field_0c;
    unsigned char reserved_10[4];
    float turns_per_second;
};

struct OrbitData {
    unsigned int field_00;
    unsigned int field_04;
    unsigned int field_08;
    float radians_per_tick;
};

struct Moby {
    unsigned char reserved[0x54];
    struct OrbitConfig *config;
    struct OrbitData *data;
};

extern unsigned int MOBY_InitTieLink__FP7TieLink(struct TieLink *link);

int TieOrbiter_Init__FP4Moby(struct Moby *moby)
{
    struct OrbitData *data = moby->data;
    struct OrbitConfig *config = moby->config;

    data->field_00 = 0;
    data->field_04 = 0;
    data->field_08 = 0;
    data->radians_per_tick = config->turns_per_second * 6.2831855f * (1.0f / 25.0f);
    config->field_0c = ((config->field_0c * 3.1415927f) / 180.0f) * (1.0f / 25.0f);
    config->field_08 = ((config->field_08 * 3.1415927f) / 180.0f) * (1.0f / 25.0f);

    return MOBY_InitTieLink__FP7TieLink((struct TieLink *)config) != 0;
}
