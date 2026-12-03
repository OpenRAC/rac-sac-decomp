/* LEVEL3.REL 0x114850, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x114854 (52 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct Actor {
    unsigned char reserved[0x64];
    unsigned int flags;
};

struct Player {
    unsigned char reserved[0xB90];
    struct Actor *actor;
};

void RATCHET_ShowClankPack__FP7RATCHETb(struct Player *player, int enabled)
{
    struct Actor *actor = player->actor;
    if (actor != 0)
        actor->flags = (actor->flags & ~0x20U) | (((enabled ^ 1U) & 1U) << 5);
}
