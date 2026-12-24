/* HenchbotGangMember_PostAnimCallback__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the end of the animation update to the state machine and the effects.
 */

typedef struct StateMachine {
    char pad_00[0x2C];
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;
} EffectCallbackManager;

typedef struct HenchbotGangMemberContent {
    char pad_00[8];
    StateMachine machine;           /* 0x08 */
    EffectCallbackManager effects;  /* 0x34 */
} HenchbotGangMemberContent;

typedef struct Moby {
    char pad_00[0x58];
    HenchbotGangMemberContent *content;     /* 0x58 */
} Moby;

extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);

void HenchbotGangMember_PostAnimCallback__FP4Moby(Moby *moby)
{
    HenchbotGangMemberContent *content = moby->content;

    PostAnimCallback__12StateMachineP4Moby(&content->machine, moby);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&content->effects, moby);
}
