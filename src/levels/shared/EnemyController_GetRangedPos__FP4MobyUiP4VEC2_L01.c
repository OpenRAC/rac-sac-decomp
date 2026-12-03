struct Vec2 {
    float x, y;
};

struct EnemySlot {
    unsigned char reserved_00[4];
    const struct Vec2 *position;
    unsigned char reserved_08[0x18];
};

struct Moby {
    unsigned char reserved[0x58];
    const struct EnemySlot *slots;
};

void EnemyController_GetRangedPos__FP4MobyUiP4VEC2(const struct Moby *moby, unsigned int index, struct Vec2 *output)
{
    unsigned int table = (unsigned int)moby->slots;
    const struct EnemySlot *slot = (const struct EnemySlot *)(table + (index << 5));
    const struct Vec2 *position = slot->position;

    output->x = position->x;
    output->y = position->y;
}
