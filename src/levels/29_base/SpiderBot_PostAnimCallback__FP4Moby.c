/* SpiderBot_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Passes the end of the animation step on to the spider bot's state machine and to its
 * effects.
 */

typedef struct StateMachine {
    char pad_00[0x7C];
} StateMachine;

typedef struct EffectCallbackManager {
    void *head;                             /* 0x00 */
} EffectCallbackManager;

typedef struct SpiderBotData {
    char pad_00[0x94];
    StateMachine machine;                   /* 0x94 */
    EffectCallbackManager effects;          /* 0x110 */
} SpiderBotData;

typedef struct Moby {
    char pad_00[0x58];
    SpiderBotData *data;                    /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void SpiderBot_PostAnimCallback__FP4Moby(Moby *moby)
{
    SpiderBotData *data = moby->data;

    PostAnimCallback__12StateMachineP4Moby(&data->machine, moby);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&data->effects, moby);
}
