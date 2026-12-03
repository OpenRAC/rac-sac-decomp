struct Player {
    unsigned char reserved[0xAB4];
    short state;
};

struct WrenchData {
    const struct Player *owner;
};

struct Moby {
    unsigned char reserved_00[0x46];
    unsigned char state;
    unsigned char reserved_47[0x11];
    const struct WrenchData *data;
};

void Wrench_ForceWrenchThrowToEnd__FP4Moby(struct Moby *wrench)
{
    if (wrench != 0) {
        const struct Player *owner = wrench->data->owner;
        if (owner != 0 && owner->state == 0x20)
            wrench->state = 3;
    }
}
