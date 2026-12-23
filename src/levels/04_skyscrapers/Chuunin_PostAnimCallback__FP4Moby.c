/* Chuunin_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the end of the animation update on to the state machine and the effects.
 */

typedef struct StateMachine {
    char pad_00[0x1B4];
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;                     /* 0x00 */
} EffectCallbackManager;

typedef struct ChuuninContent {
    char pad_00[0x20];
    StateMachine states;            /* 0x020 */
    EffectCallbackManager effects;  /* 0x1D4 */
} ChuuninContent;

typedef struct Moby {
    char pad_00[0x58];
    ChuuninContent *state;          /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void Chuunin_PostAnimCallback__FP4Moby(Moby *self)
{
    ChuuninContent *content = self->state;

    PostAnimCallback__12StateMachineP4Moby(&content->states, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&content->effects, self);
}
