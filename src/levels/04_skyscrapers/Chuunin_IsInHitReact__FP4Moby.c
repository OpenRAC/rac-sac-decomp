struct State;
struct MobyData {
    unsigned char reserved[0x24];
    const struct State *active;
};

struct Moby {
    unsigned char reserved[0x58];
    const struct MobyData *data;
};

int Chuunin_IsInHitReact__FP4Moby(const struct Moby *moby)
{
    const struct MobyData *data = moby->data;
    const unsigned char *states = (const unsigned char *)data;
    const struct State *current = data->active;

    if (current == (const struct State *)(states + 0xD4) ||
        current == (const struct State *)(states + 0xEC) ||
        current == (const struct State *)(states + 0x164))
        return 1;
    return 0;
}
