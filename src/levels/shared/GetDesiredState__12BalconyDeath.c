/* GetDesiredState__12BalconyDeath -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the current context when the owner's flag word has bit 0x8 set,
 * otherwise returns the context's alternate state if one is set, and falls
 * back to the state machine's default state.
 */

struct State;

struct BalconyDeathOwner {
    unsigned char pad_00[0x64];
    unsigned int flags;                 /* 0x64 */
};

struct BalconyDeathMachine {
    unsigned char pad_00[0x10];
    struct BalconyDeathOwner *owner;    /* 0x10 */
};

struct BalconyDeathCtx {
    unsigned char pad_00[0x4];
    struct BalconyDeathMachine *machine; /* 0x04 */
    unsigned char pad_08[0xC];
    struct State *alt;                  /* 0x14 */
};

extern struct State *GetDesiredStateDefault__12StateMachine(struct BalconyDeathMachine *self);

struct State *GetDesiredState__12BalconyDeath(struct BalconyDeathCtx *self)
{
    struct BalconyDeathMachine *machine = self->machine;

    if (machine->owner->flags & 0x8)
        return (struct State *)self;
    if (self->alt != 0)
        return self->alt;
    return GetDesiredStateDefault__12StateMachine(machine);
}
