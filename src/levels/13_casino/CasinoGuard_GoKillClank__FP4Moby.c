struct StateMachine;
struct State;

extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);

struct Object {
    unsigned char reserved_0[0x58];
    unsigned char *field_58;
    unsigned char reserved_5c[0x8];
    int field_64;
};

void CasinoGuard_GoKillClank__FP4Moby(struct Object *object)
{
    unsigned char *state_storage;

    if (object->field_64 & 1) {
        state_storage = object->field_58;
        SetActiveState__12StateMachineP5State((struct StateMachine *)(state_storage + 0xE4), (struct State *)(state_storage + 0x1E8));
    }
}
