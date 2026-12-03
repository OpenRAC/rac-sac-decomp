/* LEVEL1.REL 0x17B7C0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x17B7C8 (44 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct Actor {
    unsigned char reserved[0x64];
    unsigned int flags;
};

struct Player {
    unsigned char reserved[0x260];
    struct Actor *actor;
};

void PLAYER_ShowPlayer__FP6PLAYERb(struct Player *player, int enabled)
{
    struct Actor *actor = player->actor;
    actor->flags = (actor->flags & ~0x20U) | (((enabled ^ 1U) & 1U) << 5);
}
