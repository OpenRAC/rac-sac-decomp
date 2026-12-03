struct Moby {
    unsigned char reserved_0[0x64];
    unsigned int field_64;
};

struct StateMachine {
    unsigned char reserved_0[0x10];
    struct Moby *actor;
};

struct State {
    unsigned char reserved_0[0x4];
    struct StateMachine *machine;
};

extern void Begin__22FireProjectileWithTurn(struct State *state);

void Begin__10Drone_Fire(struct State *state)
{
    struct Moby *fields_1;

    fields_1 = state->machine->actor;
    fields_1->field_64 |= 0x40000;
    Begin__22FireProjectileWithTurn(state);
}
