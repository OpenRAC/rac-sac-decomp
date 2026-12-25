/* GadgetBot_GoToScanner__FP4MobyT0 -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the bot that the player controls to a scanner. Returns 1 when it goes, 0
 * when the bot is inactive, dead, another one or not allowed to.
 */

typedef struct GBP_GoToScanner {
    char pad_00[0x4];
} GBP_GoToScanner;

typedef struct GadgetBotState {
    char pad_000[0x1D4];
    GBP_GoToScanner goToScanner; /* 0x1D4 */
    char pad_1D8[0x48];
    int unk_220; /* 0x220 */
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
extern int GadgetBot_IsDead__FP4Moby(Moby *moby);
extern void Activate__15GBP_GoToScannerP4Moby(GBP_GoToScanner *self, Moby *scanner);

int GadgetBot_GoToScanner__FP4MobyT0(Moby *self, Moby *scanner)
{
    GadgetBotState *state;

    if (!(self->flags & 1)) {
        return 0;
    }
    state = self->state;
    if (GadgetBot_IsDead__FP4Moby(self) || self != D_L04_00289A14.moby || !state->unk_220) {
        return 0;
    }
    Activate__15GBP_GoToScannerP4Moby(&state->goToScanner, scanner);
    return 1;
}
