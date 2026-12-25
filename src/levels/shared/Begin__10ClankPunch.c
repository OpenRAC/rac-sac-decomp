/* Begin__10ClankPunch -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the base punch start, activates the punch state on the player's fist
 * state machine and spawns the fist streak.
 */

struct Moby;
struct FistStreakConfig;

typedef struct State {
    char pad_00[0x4];
} State;

typedef struct FistMachine {
    char pad_00[0x14];
} FistMachine;

typedef struct PLAYER {
    char pad_000[0x260];
    struct Moby *moby;          /* 0x260 */
    char pad_264[0xADC];
    FistMachine fists;          /* 0xD40 */
    State fistPunch;            /* 0xD54 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;             /* 0x10 */
} StateMachine;

typedef struct ClankPunch {
    char pad_00[0x4];
    StateMachine *machine;      /* 0x04 */
} ClankPunch;

extern const struct FistStreakConfig D_L01_002AB4D8;

extern void Begin__5Punch(ClankPunch *self);
extern void SetActiveState__12StateMachineP5State(FistMachine *machine, State *state);
extern void FistStreak_Spawn__FP4MobyPC16FistStreakConfig(struct Moby *moby, const struct FistStreakConfig *config);

void Begin__10ClankPunch(ClankPunch *self)
{
    PLAYER *player;

    Begin__5Punch(self);
    player = self->machine->player;
    SetActiveState__12StateMachineP5State(&player->fists, &player->fistPunch);
    FistStreak_Spawn__FP4MobyPC16FistStreakConfig(player->moby, &D_L01_002AB4D8);
}
