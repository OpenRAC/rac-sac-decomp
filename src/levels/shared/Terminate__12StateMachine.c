struct StateVtable {
    unsigned char prefix[0x48];
    short terminate_adjustment;
    void (*terminate)(void *state);
};

struct State {
    unsigned char prefix[0x8];
    const struct StateVtable *vtable;
};

struct StateOwner {
    unsigned char prefix[0x4];
    struct State *active;
};

void Terminate__12StateMachine(struct StateOwner *owner)
{
    struct State *active = owner->active;

    if (active != 0) {
        const struct StateVtable *vtable = active->vtable;
        vtable->terminate((unsigned char *)active + vtable->terminate_adjustment);
        owner->active = 0;
    }
}
