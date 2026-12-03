struct State;

struct Player {
    unsigned char reserved[0xAB8];
    const struct State *state;
};

int CLANK_IsDying__FP6PLAYER(const struct Player *player)
{
    const unsigned char *states = (const unsigned char *)player;
    const struct State *current = player->state;
    int dying = 0;

    if (current == (const struct State *)(states + 0xC3C) ||
        current == (const struct State *)(states + 0xBA8) ||
        current == (const struct State *)(states + 0xC48) ||
        current == (const struct State *)(states + 0xC54) ||
        current == (const struct State *)(states + 0xD00))
        dying = 1;
    return dying;
}
