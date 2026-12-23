/* GetDesiredState__18StaticMidge_Static -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in this state until its attack is over, then asks the state machine;
 * when the machine picks this state again, the state is ended and begun anew.
 */

struct StateMachine;

typedef struct StateVtable {
    char pad_00[0x20];
    short beginDelta;           /* 0x20 */
    short beginIndex;
    void (*begin)(void *self);
    char pad_28[0x20];
    short endDelta;             /* 0x48 */
    short endIndex;
    void (*end)(void *self);
} StateVtable;

typedef struct StaticMidge_Static {
    int unk_00;
    struct StateMachine *machine; /* 0x04 */
    const StateVtable *vtable;  /* 0x08 */
    int unk_0C;
    unsigned char finished;     /* 0x10 */
} StaticMidge_Static;

extern StaticMidge_Static *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

StaticMidge_Static *GetDesiredState__18StaticMidge_Static(StaticMidge_Static *self)
{
    struct StateMachine *machine = self->machine;
    StaticMidge_Static *next;

    if (!self->finished)
        return self;

    next = GetDesiredStateDefault__12StateMachine(machine);
    if (next == self) {
        next->vtable->end((char *)next + next->vtable->endDelta);
        next->vtable->begin((char *)next + next->vtable->beginDelta);
    }
    return next;
}
