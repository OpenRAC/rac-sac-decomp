struct StateMachine;
struct State;

extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);

struct Object {
    unsigned char reserved_0[0x58];
    unsigned char *field_58;
};

void GadgetBot_StartCelebrate__FP4Moby(struct Object *object)
{
    unsigned char *state_storage;

    state_storage = object->field_58;
    SetActiveState__12StateMachineP5State((struct StateMachine *)(state_storage + 0x38), (struct State *)(state_storage + 0x17C));
    SetActiveState__12StateMachineP5State((struct StateMachine *)(state_storage + 0x24), (struct State *)(state_storage + 0xF4));
}
