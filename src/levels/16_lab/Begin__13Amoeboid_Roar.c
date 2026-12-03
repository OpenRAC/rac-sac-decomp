struct MobyState {
    unsigned char reserved_0[0x288];
    unsigned int field_288;
    unsigned int field_28c;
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

extern void Begin__12PlayAnimTurn(struct State *state);

void Begin__13Amoeboid_Roar(struct State *state)
{
    struct MobyState *fields_1;

    fields_1 = state->machine->actor->data;
    fields_1->field_28c = 0xf0;
    fields_1->field_288 = 0;
    Begin__12PlayAnimTurn(state);
}
