/* ArenaReaperBeast_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the post-animation callback to the beast's state machine and to its effects.
 */

typedef struct Moby {
    char pad_00[0x58];
    struct ArenaReaperBeast *state; /* 0x58 */
} Moby;

typedef struct ArenaStateMachine {
    char pad_00[0x2F4];
} ArenaStateMachine;

typedef struct EffectCallbackManager {
    int unk_00;
} EffectCallbackManager;

typedef struct ArenaReaperBeast {
    char pad_00[0x88];
    ArenaStateMachine machine;     /* 0x088 */
    EffectCallbackManager effects; /* 0x37C */
} ArenaReaperBeast;

extern void PostAnimCallback__12StateMachineP4Moby(ArenaStateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void ArenaReaperBeast_PostAnimCallback__FP4Moby(Moby *moby)
{
    ArenaReaperBeast *beast = moby->state;

    PostAnimCallback__12StateMachineP4Moby(&beast->machine, moby);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&beast->effects, moby);
}
