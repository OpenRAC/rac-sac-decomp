/* NightWatchmanStatic_Update__FP4Mobyf -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a static night watchman. While the game target is outside his trigger,
 * his flag 0x20 is set and his spotlight is switched off; otherwise the flag is
 * cleared and his state machine is updated.
 */

typedef struct Trigger Trigger;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
} StateMachine;

typedef struct NightWatchmanParams {
    char pad_00[0x8];
    const Trigger *trigger;                 /* 0x08 */
} NightWatchmanParams;

typedef struct NightWatchmanState {
    char pad_00[0x7C];
    StateMachine machine;                   /* 0x7C */
} NightWatchmanState;

typedef struct Moby {
    char pad_00[0x54];
    NightWatchmanParams *params;            /* 0x54 */
    NightWatchmanState *state;              /* 0x58 */
    char pad_5C[0x8];
    int flags;                              /* 0x64 */
} Moby;

extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const Trigger *trigger);
extern void NightWatchmanShared_TurnOffSpotlight__FP4Moby(Moby *moby);
extern void NightWatchmanShared_PreUpdate__FP4Moby(Moby *moby);
extern void Update__12StateMachinef(StateMachine *self, float dt);

void NightWatchmanStatic_Update__FP4Mobyf(Moby *moby, float dt)
{
    const Trigger *trigger = moby->params->trigger;
    NightWatchmanState *state = moby->state;

    if (trigger != 0 && !GAMETARGET_CheckInsideTrigger__FPC7Trigger(trigger)) {
        moby->flags |= 0x20;
        NightWatchmanShared_TurnOffSpotlight__FP4Moby(moby);
    } else {
        moby->flags &= ~0x20;
        NightWatchmanShared_PreUpdate__FP4Moby(moby);
        Update__12StateMachinef(&state->machine, dt);
    }
}
