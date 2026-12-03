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

extern void Begin__11BasicGetHit(struct State *state);

void Begin__10BasicDeath(struct State *state)
{
    struct Moby *fields_1;

    fields_1 = state->machine->actor;
    fields_1->field_64 |= 8;
    Begin__11BasicGetHit(state);
}
