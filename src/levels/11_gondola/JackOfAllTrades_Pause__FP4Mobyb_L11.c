struct StateMachine;
struct State;

extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);

struct Object {
    unsigned char reserved_0[0x58];
    unsigned char *field_58;
};

void JackOfAllTrades_Pause__FP4Mobyb(struct Object *object, int argument_2)
{
    unsigned char *state_storage;

    state_storage = object->field_58;
    if (argument_2 != 0) {
        SetActiveState__12StateMachineP5State((struct StateMachine *)(state_storage + 0x10C), (struct State *)(state_storage + 0x70));
        return;
    }
    SetActiveState__12StateMachineP5State((struct StateMachine *)(state_storage + 0x10C), (struct State *)(state_storage + 0xA8));
}
