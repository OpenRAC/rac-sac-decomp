struct State;
struct MobyData {
    unsigned char reserved[0x28];
    const struct State *active;
};

struct Moby {
    unsigned char reserved[0x58];
    const struct MobyData *data;
    unsigned char reserved_5c[8];
    unsigned int flags;
};

int CactusPirate_CanBeSpongeTarget__FP4Moby(const struct Moby *moby)
{
    unsigned int state = moby->flags & 7;

    if (state == 1) {
        const struct MobyData *data = moby->data;
        return data->active != (const struct State *)((const unsigned char *)data + 0x38) ? state : 0;
    }
    return 0;
}
