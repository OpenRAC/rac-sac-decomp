struct EnemyEntry {
    unsigned char reserved[0x1A];
    unsigned short flags;
    unsigned char reserved_1c[4];
};

struct ControllerData {
    unsigned char reserved[0x195];
    unsigned char ranged_count;
};

struct Moby {
    unsigned char reserved[0x58];
    struct ControllerData *data;
};

void EnemyController_StopRanged__FP4MobyUi(struct Moby *moby, unsigned int index)
{
    struct ControllerData *data = moby->data;
    struct EnemyEntry *enemy = (struct EnemyEntry *)((unsigned char *)data + index * 0x20);
    unsigned short flags = enemy->flags;

    if (flags & 0x20) {
        enemy->flags = flags & 0xFFDF;
        --data->ranged_count;
        flags = enemy->flags;
        if (flags & 0x40)
            enemy->flags = flags & 0xFFBF;
    }
}
