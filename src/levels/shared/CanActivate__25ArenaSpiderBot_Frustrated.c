struct ActorData {
    unsigned char reserved[0x48];
    float field_48;
};

struct Actor {
    unsigned char reserved[0x58];
    struct ActorData *data;
};

struct StateMachine {
    unsigned char reserved[0x10];
    struct Actor *actor;
};

struct State {
    unsigned char reserved[0x4];
    struct StateMachine *machine;
};

int CanActivate__25ArenaSpiderBot_Frustrated(const struct State *object)
{
    int eligible = 1;

    if (!(object->machine->actor->data->field_48 < -10.0f))
        eligible = 0;
    return eligible;
}
