struct StateMachine;
struct State;

extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);

struct Object_4 {
    unsigned char reserved_0[0x10];
    unsigned char *field_10;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void Begin__21QwarkRemoteControlled(struct Object *object)
{
    unsigned char *state_storage;

    state_storage = object->field_4->field_10;
    SetActiveState__12StateMachineP5State((struct StateMachine *)(state_storage + 0xC40), (struct State *)(state_storage + 0xBC4));
}
