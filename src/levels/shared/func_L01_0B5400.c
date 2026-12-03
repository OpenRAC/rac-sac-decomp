struct StateVtable {
    unsigned char prefix[0x10];
    short terminate_adjustment;
    void (*terminate)(void *state);
};

struct State {
    unsigned char prefix[0xC];
    const struct StateVtable *vtable;
};

struct StateOwner {
    unsigned char prefix[0x80];
    struct State *active;
};

void func_L01_0B5400(struct StateOwner *owner)
{
    struct State *active = owner->active;

    if (active != 0) {
        const struct StateVtable *vtable = active->vtable;
        vtable->terminate((unsigned char *)active + vtable->terminate_adjustment);
        owner->active = 0;
    }
}
