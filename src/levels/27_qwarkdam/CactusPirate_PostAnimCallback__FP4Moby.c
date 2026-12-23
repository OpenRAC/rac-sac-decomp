/* CactusPirate_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the end of an animation step to the pirate's state machine and effects.
 */

typedef struct StateMachine {
    char pad_00[0xFC];
} StateMachine;

typedef struct EffectCallbackManager {
    void *first;                            /* 0x00 */
} EffectCallbackManager;

typedef struct PirateData {
    char pad_00[0x24];
    StateMachine machine;                   /* 0x024 */
    EffectCallbackManager effects;          /* 0x120 */
} PirateData;

typedef struct Moby {
    char pad_00[0x58];
    PirateData *state;                      /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void CactusPirate_PostAnimCallback__FP4Moby(Moby *moby)
{
    PirateData *data = moby->state;

    PostAnimCallback__12StateMachineP4Moby(&data->machine, moby);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&data->effects, moby);
}
