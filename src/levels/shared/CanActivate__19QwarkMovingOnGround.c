struct Actor {
    unsigned char reserved[0x90];
    float field_90;
};

struct StateMachine {
    unsigned char reserved[0x10];
    struct Actor *actor;
};

struct State {
    unsigned char reserved[0x4];
    struct StateMachine *machine;
};

int CanActivate__19QwarkMovingOnGround(const struct State *object)
{
    int eligible = 1;

    if (!(object->machine->actor->field_90 > 0.1f))
        eligible = 0;
    return eligible;
}
