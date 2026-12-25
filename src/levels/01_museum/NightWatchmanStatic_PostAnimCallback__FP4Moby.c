/* NightWatchmanStatic_PostAnimCallback__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After animation, updates the flashlight, then the state machine and the effects
 * of a standing watchman.
 */

typedef struct StateMachine {
    char pad_00[0x7C];
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;
} EffectCallbackManager;

typedef struct WatchmanVars {
    char pad_00[0x7C];
    StateMachine machine;                   /* 0x7C */
    EffectCallbackManager effects;          /* 0xF8 */
} WatchmanVars;

typedef struct Moby {
    char pad_00[0x58];
    WatchmanVars *vars;                     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
} Moby;

extern void NightWatchmanShared_PostAnim__FP4Moby(Moby *moby);
extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void NightWatchmanStatic_PostAnimCallback__FP4Moby(Moby *moby)
{
    WatchmanVars *vars;

    moby->flags &= ~0x40000;
    NightWatchmanShared_PostAnim__FP4Moby(moby);
    vars = moby->vars;
    PostAnimCallback__12StateMachineP4Moby(&vars->machine, moby);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&vars->effects, moby);
}
