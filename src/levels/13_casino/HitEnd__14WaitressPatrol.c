struct StateMachine;
struct State;

extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);

struct Object_4_10 {
    unsigned char reserved_0[0x58];
    unsigned char *field_58;
};

struct Object_4 {
    unsigned char reserved_0[0x10];
    struct Object_4_10 *field_10;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
    unsigned char reserved_8[0x24];
    signed char field_2c;
};

void HitEnd__14WaitressPatrol(struct Object *object)
{
    unsigned char *state_storage;

    object->field_2c = 1;
    state_storage = object->field_4->field_10->field_58;
    SetActiveState__12StateMachineP5State((struct StateMachine *)(state_storage + 0x78), (struct State *)(state_storage + 0xD0));
}
