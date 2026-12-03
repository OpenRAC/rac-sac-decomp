struct MobyState {
    unsigned char reserved_0[0x3E8];
    unsigned int field_3e8;
    unsigned int field_3ec;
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

extern void Begin__13ArenaPlayAnim(struct State *state);

void Begin__18ArenaAmoeboid_Roar(struct State *state)
{
    struct MobyState *fields_1;

    fields_1 = state->machine->actor->data;
    fields_1->field_3ec = 0xf0;
    fields_1->field_3e8 = 0;
    Begin__13ArenaPlayAnim(state);
}
