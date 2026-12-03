struct MobyState {
    unsigned char reserved_0[0x2C];
    unsigned int field_2c;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct MobyState *data;
};

struct StateMachine {
    unsigned char reserved_0[0x10];
    struct Moby *actor;
};

struct State {
    unsigned char reserved_0[0x4];
    struct StateMachine *machine;
};

extern void Begin__16ArenaWindUpMelee(struct State *state);

void Begin__18MaceGladiator_Slam(struct State *state)
{
    state->machine->actor->data->field_2c = 0;
    Begin__16ArenaWindUpMelee(state);
}
