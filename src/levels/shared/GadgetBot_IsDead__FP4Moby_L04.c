/* GadgetBot_IsDead__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether an active bot is dead. The bot that the player controls keeps its
 * death state in another place than the others.
 */

typedef struct GadgetBotDeath {
    char pad_00[0x4];
} GadgetBotDeath;

typedef struct GadgetBotState {
    char pad_000[0xC4];
    GadgetBotDeath death; /* 0x0C4 */
    char pad_0C8[0xA8];
    GadgetBotDeath playerDeath; /* 0x170 */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned char flags; /* 0x64 */
} Moby;

typedef struct PlayerBot {
    Moby *moby;
} PlayerBot;

extern PlayerBot D_L04_00289A14;
extern int isDead__14GadgetBotDeath(GadgetBotDeath *self);

int GadgetBot_IsDead__FP4Moby(Moby *self)
{
    GadgetBotState *state = self->state;

    if (!(self->flags & 1)) {
        return 0;
    }
    if (self == D_L04_00289A14.moby) {
        return isDead__14GadgetBotDeath(&state->playerDeath);
    }
    return isDead__14GadgetBotDeath(&state->death);
}
