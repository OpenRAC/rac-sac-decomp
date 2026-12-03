struct Slot {
    unsigned char reserved_00[0x1A];
    unsigned short flags;
    unsigned char reserved_1c[4];
};

struct Table {
    unsigned char reserved[0x58];
    struct Slot *slots;
};

struct TyranoidData {
    unsigned char reserved_00[0x20];
    const struct Table *table;
    unsigned char reserved_24[0x1C];
    unsigned int index;
};

struct Moby {
    unsigned char reserved[0x58];
    const struct TyranoidData *data;
};

struct StateMachine {
    unsigned char reserved[0x10];
    const struct Moby *actor;
};

struct State {
    unsigned char reserved[4];
    const struct StateMachine *machine;
};

void End__24Tyranoid_SuperRollAttack(struct State *state)
{
    const struct TyranoidData *data = state->machine->actor->data;
    struct Slot *slot = &data->table->slots[data->index];

    slot->flags &= 0xFFEF;
}
