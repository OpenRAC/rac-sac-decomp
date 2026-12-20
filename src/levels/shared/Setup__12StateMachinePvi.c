/* Setup__12StateMachinePvi -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the setup virtual of every state in the machine's list, then stores
 * the owner pointer when the count is positive.
 */

typedef struct VtblEntry {
    short delta;
    short index;
    void (*func)(void *self);
} VtblEntry;

typedef struct State {
    struct State *next;     /* 0x0 */
    char pad_04[0x4];
    VtblEntry *vtable;      /* 0x8 */
} State;

typedef struct StateMachine {
    State *head;            /* 0x0 */
    char pad_04[0x8];
    void *owner;            /* 0xC */
} StateMachine;

void Setup__12StateMachinePvi(StateMachine *self, void *owner, int count)
{
    State *state;

    for (state = self->head; state != 0; state = state->next) {
        state->vtable[3].func((char *)state + state->vtable[3].delta);
    }
    if (count > 0) {
        self->owner = owner;
    }
}
