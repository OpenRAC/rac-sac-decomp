/* WeaponPickup_UpdateJetBootsCutscene__FP4Moby -- 216 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Steps the jet boots cutscene: takes over the controls and starts the player
 * animation, then removes the pickup once the boots are on.
 */

typedef struct State State;

typedef struct StateMachine {
    State *first;       /* 0x00 */
    State *current;     /* 0x04 */
    char pad_08[0xC];
} StateMachine;         /* 0x14 */

typedef struct PLAYER {
    char pad_000[0x264];
    unsigned int abilities;     /* 0x264 */
    char pad_268[0x84C];
    StateMachine states;        /* 0xAB4 */
    char stateBootsStart[0x10]; /* 0xAC8 */
    char stateBootsLoop[0x10];  /* 0xAD8 */
} PLAYER;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;        /* 0x46 */
    char pad_47[0x29];
    float timer;                /* 0x70 */
} Moby;

extern struct PlayerGlobal {
    PLAYER *player;
} g_pActivePlayer;
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void WeaponPickup_CleanupJumpBoots__FP4Moby(Moby *self);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void WeaponPickup_UpdateJetBootsCutscene__FP4Moby(Moby *self)
{
    PLAYER *player;

    self->timer += 1.0f / 25.0f;
    player = g_pActivePlayer.player;
    if (self->phase == 0) {
        CONTROLLER_SetActiveContext__FUi(0x1000);
        SetActiveState__12StateMachineP5State(&player->states, (State *)player->stateBootsStart);
        self->timer = 0.0f;
        self->phase = 1;
    } else if (self->phase == 1) {
        if (self->timer >= 0.25f) {
            SetActiveState__12StateMachineP5State(&player->states, (State *)player->stateBootsLoop);
            self->phase = 2;
        }
    } else if (player->abilities & 2) {
        WeaponPickup_CleanupJumpBoots__FP4Moby(self);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
