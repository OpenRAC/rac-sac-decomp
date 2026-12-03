/* LEVEL4.REL 0x0F49B8, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0F49D7 (72 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct State;
struct StateMachine;
extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *machine);
extern struct State *GetDesiredState__10BasicMelee(struct State *state);

struct ActorData {
    unsigned char reserved[0x11C];
    int field_11c;
};

struct Moby {
    unsigned char reserved[0x58];
    const struct ActorData *data;
};

struct StateMachine {
    unsigned char reserved[0x10];
    const struct Moby *moby;
};

struct State {
    unsigned char reserved[4];
    struct StateMachine *machine;
};

struct State *GetDesiredState__10HBA_Attack(struct State *state)
{
    struct StateMachine *machine = state->machine;

    const struct Moby *moby = machine->moby;

    if (moby->data->field_11c != 0)
        return GetDesiredState__10BasicMelee(state);
    return GetDesiredStateDefault__12StateMachine(machine);
}
