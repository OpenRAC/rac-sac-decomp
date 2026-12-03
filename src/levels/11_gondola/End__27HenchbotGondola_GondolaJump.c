struct Actor {
    unsigned char reserved[0x64];
    unsigned int flags;
};

struct StateMachine {
    unsigned char reserved[0x10];
    struct Actor *actor;
};

struct ActorState {
    unsigned char reserved[0x4];
    struct StateMachine *machine;
};

void End__27HenchbotGondola_GondolaJump(struct ActorState *state)
{
    struct Actor *actor = state->machine->actor;
    actor->flags &= 0xFEFFFFFFU;
}
