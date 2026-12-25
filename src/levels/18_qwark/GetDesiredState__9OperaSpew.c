/* GetDesiredState__9OperaSpew -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in this state while the timer runs, then returns the default state of the
 * machine.
 */

struct State;
struct StateMachine;

typedef struct OperaSpew {
    char pad_00[0x4];
    struct StateMachine *machine; /* 0x04 */
    char pad_08[0xC];
    float timer; /* 0x14 */
} OperaSpew;

extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

struct State *GetDesiredState__9OperaSpew(OperaSpew *self)
{
    struct StateMachine *machine = self->machine;

    if (self->timer > 0.0f) {
        return (struct State *)self;
    }
    return GetDesiredStateDefault__12StateMachine(machine);
}
