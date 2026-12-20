/* GetDesiredState__10ArenaSwarm -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the context's stored state when the inner object's mode field equals 1;
 * otherwise returns the state machine's default state.
 */

struct State;

struct ArenaSwarmInner {
    unsigned char pad_00[0x4];
    int mode;                           /* 0x04 */
};

struct ArenaSwarmMachine {
    unsigned char pad_00[0xC];
    struct ArenaSwarmInner *inner;      /* 0x0C */
};

struct ArenaSwarmCtx {
    unsigned char pad_00[0x4];
    struct ArenaSwarmMachine *machine;  /* 0x04 */
    unsigned char pad_08[0x18];
    struct State *stored;               /* 0x20 */
};

extern struct State *GetDesiredStateDefault__12StateMachine(struct ArenaSwarmMachine *self);

struct State *GetDesiredState__10ArenaSwarm(struct ArenaSwarmCtx *self)
{
    struct ArenaSwarmMachine *machine = self->machine;

    if (machine->inner->mode == 1)
        return self->stored;
    return GetDesiredStateDefault__12StateMachine(machine);
}
