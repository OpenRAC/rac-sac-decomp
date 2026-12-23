/* MoneyClipLure_UpdateWaitGround__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits for the landing animation to finish, then switches the lure to its next
 * mode; the mover keeps being updated meanwhile.
 */

typedef struct MoverMoby {
    int unk_00;
} MoverMoby;

typedef struct LureState {
    char pad_00[0x64];
    int timer;       /* 0x64 */
    MoverMoby mover; /* 0x68 */
} LureState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    LureState *state; /* 0x58 */
} Moby;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(MoverMoby *mover);

void MoneyClipLure_UpdateWaitGround__FP4Moby(Moby *self)
{
    LureState *state = self->state;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        self->mode = 3;
        state->timer = 0;
    }
    MOVERMOBY_UpdateMoverMoby__FP9MoverMoby(&state->mover);
}
