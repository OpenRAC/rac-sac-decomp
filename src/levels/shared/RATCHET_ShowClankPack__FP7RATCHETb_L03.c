struct Actor {
    unsigned char reserved[0x64];
    int flags;
};

struct Player {
    unsigned char reserved[0xB90];
    struct Actor *actor;
};

void RATCHET_ShowClankPack__FP7RATCHETb(struct Player *player, int enabled)
{
    struct Actor *actor = player->actor;
    if (actor != 0)
        actor->flags = (actor->flags & ~0x20) | (((enabled ^ 1) & 1) << 5);
}
