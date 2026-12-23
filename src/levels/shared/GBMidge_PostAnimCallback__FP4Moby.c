/* GBMidge_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the end of the animation step to the state machine and the effects.
 */

struct Moby;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct EffectCallbackManager {
    void *head;                             /* 0x00 */
} EffectCallbackManager;

typedef struct GBMidgeContent {
    char pad_00[0x20];
    StateMachine machine;                   /* 0x20 */
    char pad_34[0x58];
    EffectCallbackManager effects;          /* 0x8C */
} GBMidgeContent;

typedef struct Moby {
    char pad_00[0x58];
    GBMidgeContent *state;                  /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void GBMidge_PostAnimCallback__FP4Moby(Moby *self)
{
    GBMidgeContent *content = self->state;

    PostAnimCallback__12StateMachineP4Moby(&content->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&content->effects, self);
}
