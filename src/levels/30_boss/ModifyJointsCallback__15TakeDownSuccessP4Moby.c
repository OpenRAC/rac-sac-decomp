struct AnimTranslator;
struct Moby;

struct StateMachine {
    unsigned char reserved[0xC];
    struct AnimTranslator *translator;
};

struct State {
    unsigned char reserved[4];
    const struct StateMachine *machine;
};

extern void AnimTranslator_ModifyJoints__FP14AnimTranslatorP4Moby(
    struct AnimTranslator *translator, struct Moby *moby);

void ModifyJointsCallback__15TakeDownSuccessP4Moby(struct State *state, struct Moby *moby)
{
    AnimTranslator_ModifyJoints__FP14AnimTranslatorP4Moby(state->machine->translator, moby);
}
