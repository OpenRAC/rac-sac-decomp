/* PirateMelee_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the animation callback of a melee pirate on to its state machine
 * and to its effect manager.
 */

struct Moby;

typedef struct StateMachine {
    char pad_00[0x114 - 0x3C];
} StateMachine;

typedef struct EffectCallbackManager {
    void *first;
} EffectCallbackManager;

typedef struct PirateContent {
    char pad_00[0x3C];
    StateMachine machine;               /* 0x3C */
    EffectCallbackManager effects;      /* 0x114 */
} PirateContent;

typedef struct Moby {
    char pad_00[0x58];
    PirateContent *content;             /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *machine, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *effects, Moby *moby);

void PirateMelee_PostAnimCallback__FP4Moby(Moby *self)
{
    PirateContent *content = self->content;

    PostAnimCallback__12StateMachineP4Moby(&content->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&content->effects, self);
}
