struct Context4 {
    unsigned char reserved[0x45];
    unsigned char field_45;
};

struct Context3 {
    unsigned char reserved[0x54];
    struct Context4 *context_54;
};

struct Actor {
    unsigned char reserved[0x54];
    struct Context3 *context_54;
};

struct StateMachine {
    unsigned char reserved[0x10];
    struct Actor *actor;
};

struct State {
    unsigned char reserved[0x4];
    struct StateMachine *machine;
};

int CanActivate__18Amoeboid_Suspended(const struct State *object)
{
    return object->machine->actor->context_54->context_54->field_45 != 0;
}
