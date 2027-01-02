/* Timestep__9OperaSpewf -- 116 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts the timer down by one frame and, when it runs out while this is the current
 * state, sets the state up again.
 * The parameter is not used.
 */

typedef struct StateVtable {
    char pad_00[0x20];
    short setupDelta; /* 0x20 */
    short setupIndex; /* 0x22 */
    void (*setup)(void *self); /* 0x24 */
} StateVtable;

typedef struct State {
    void *field_00; /* 0x00 */
    struct StateMachine *machine; /* 0x04 */
    const StateVtable *vtable; /* 0x08 */
} State;

typedef struct StateMachine {
    State *first; /* 0x00 */
    State *current; /* 0x04 */
} StateMachine;

typedef struct OperaSpew {
    State base; /* 0x00 */
    const void *config; /* 0x0C */
    char pad_10[0x4];
    float timer; /* 0x14 */
} OperaSpew;

void Timestep__9OperaSpewf(OperaSpew *self, float deltaTime)
{
    if (self->timer > 0.0f) {
        self->timer -= 1.0f / 25.0f;
        if (self->timer <= 0.0f) {
            State *current = self->base.machine->current;

            if (current == &self->base) {
                current->vtable->setup((char *)current + current->vtable->setupDelta);
            }
        }
    }
}
