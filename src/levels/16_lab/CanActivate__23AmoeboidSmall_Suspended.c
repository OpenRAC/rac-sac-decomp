struct Context4 {
    unsigned char reserved[0x45];
    unsigned char field_45;
};

struct Context3 {
    unsigned char reserved[0x48];
    struct Context4 *context_48;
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

int CanActivate__23AmoeboidSmall_Suspended(const struct State *object)
{
    return object->machine->actor->context_54->context_48->field_45 != 0;
}
