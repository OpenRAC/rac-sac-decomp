/* Update__10ClankDrownf -- 124 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Once the drowning animation has ended, fades the screen to black and then
 * requests the restart of the level.
 */

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[8];
    int unk_26C;                    /* 0x26C */
    char pad_270[0x14C];
    int anim;                       /* 0x3BC */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(PLAYER *player);

void Update__10ClankDrownf(State *self, float dt)
{
    PLAYER *player = self->machine->player;

    player->unk_26C = 1;
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            player->anim = 0;
            MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 0, 0.0f);
            PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(player);
        }
    }
}
