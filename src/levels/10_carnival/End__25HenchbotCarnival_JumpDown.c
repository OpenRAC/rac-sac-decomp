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

void End__25HenchbotCarnival_JumpDown(struct ActorState *state)
{
    struct Actor *actor = state->machine->actor;
    actor->flags &= 0xFEFFFFFFU;
}
