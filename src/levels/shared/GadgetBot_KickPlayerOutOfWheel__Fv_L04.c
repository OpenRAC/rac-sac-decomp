/* GadgetBot_KickPlayerOutOfWheel__Fv -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the player bot, if there is one, leave its wheel.
 */

typedef struct GBP_Wheel {
    int unk_00;                     /* 0x00 */
} GBP_Wheel;

typedef struct BotState {
    char pad_00[0x198];
    GBP_Wheel wheel;                /* 0x198 */
} BotState;

typedef struct Moby {
    char pad_00[0x58];
    BotState *state;                /* 0x58 */
} Moby;

typedef struct PlayerBot {
    Moby *moby;                     /* 0x00 */
} PlayerBot;

extern PlayerBot D_L04_00289A14;

extern void KickOut__9GBP_Wheel(GBP_Wheel *self);

void GadgetBot_KickPlayerOutOfWheel__Fv(void)
{
    Moby *player = D_L04_00289A14.moby;

    if (player != 0)
        KickOut__9GBP_Wheel(&player->state->wheel);
}
