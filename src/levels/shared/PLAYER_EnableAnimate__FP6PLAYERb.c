struct Actor {
    unsigned char reserved[0x64];
    int flags;
};

struct Player {
    unsigned char reserved[0x260];
    struct Actor *actor;
};

void PLAYER_EnableAnimate__FP6PLAYERb(struct Player *player, int enabled)
{
    struct Actor *actor = player->actor;
    if (actor != 0)
        actor->flags = (actor->flags & ~0x800) | (((enabled ^ 1) & 1) << 11);
}
