struct Spotlight;

struct MobyData {
    unsigned char reserved[0x2C];
    struct Spotlight *spotlight;
};

struct Moby {
    unsigned char reserved[0x58];
    const struct MobyData *data;
};

extern void Spotlight_Destroy__FP9Spotlight(struct Spotlight *spotlight);

void NightWatchmanShared_Term__FP4Moby(struct Moby *moby)
{
    struct Spotlight *light = moby->data->spotlight;

    if (light != 0)
        Spotlight_Destroy__FP9Spotlight(light);
}
