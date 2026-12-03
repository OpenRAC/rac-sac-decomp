/* LEVEL1.REL 0x17B900, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x17B904 (52 bytes linked). Recover the original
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

void PLAYER_EnableAnimate__FP6PLAYERb(struct Player *player, int enabled)
{
    struct Actor *actor = player->actor;
    if (actor != 0)
        actor->flags = (actor->flags & ~0x800U) | (((enabled ^ 1U) & 1U) << 11);
}
