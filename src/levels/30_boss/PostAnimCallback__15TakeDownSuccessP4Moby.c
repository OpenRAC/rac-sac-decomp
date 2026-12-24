/* PostAnimCallback__15TakeDownSuccessP4Moby -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the animation translator of the state machine finish the moby's animation
 * step.
 */

struct AnimTranslator;
struct Moby;
struct MATRIX4;

typedef struct StateMachine {
    char pad_00[0xC];
    struct AnimTranslator *translator; /* 0x0C */
} StateMachine;

typedef struct State {
    char pad_00[4];
    const StateMachine *machine;    /* 0x04 */
} State;

extern void AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(
    struct AnimTranslator *translator, struct Moby *moby, struct MATRIX4 *matrix);

void PostAnimCallback__15TakeDownSuccessP4Moby(State *self, struct Moby *moby)
{
    AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(self->machine->translator, moby, 0);
}
