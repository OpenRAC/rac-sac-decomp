struct Actor {
    unsigned char reserved[0x64];
    int flags;
};

struct Player {
    unsigned char reserved[0x260];
    struct Actor *actor;
};

void PLAYER_ShowPlayer__FP6PLAYERb(struct Player *player, int enabled)
{
    struct Actor *actor = player->actor;
    actor->flags = (actor->flags & ~0x20) | (((enabled ^ 1) & 1) << 5);
}
