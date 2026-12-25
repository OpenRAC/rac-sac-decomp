/* OperaClam_PostAnimCallback__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the animation callbacks of the clam's state machine and effects, then sets
 * the clam's height, which depends on whether animation 6 plays.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

typedef struct EffectCallbackManager {
    void *first;                    /* 0x00 */
} EffectCallbackManager;

typedef struct ClamContent {
    char pad_00[0x38];
    StateMachine machine;           /* 0x38 */
    EffectCallbackManager effects;  /* 0x4C */
} ClamContent;

typedef struct Moby {
    char pad_00[0x34];
    float height;                   /* 0x34 */
    char pad_38[0x20];
    ClamContent *state;             /* 0x58 */
} Moby;

extern float D_L18_002141F8;
extern float D_L18_002141FC;
extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);

void OperaClam_PostAnimCallback__FP4Moby(Moby *self)
{
    ClamContent *state = self->state;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
    if (MOBY_GetMobyAnim__FPC4Moby(self) == 6) {
        self->height = D_L18_002141F8;
    } else {
        self->height = D_L18_002141FC;
    }
}
