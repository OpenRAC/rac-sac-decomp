/* GetDesiredState__15ArenaRushAttack -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the rush active until its phase is 6, then returns the next state that
 * was set for it or asks the state machine for one; when the machine picks the
 * rush again, it is ended and begun anew.
 */

typedef struct VTableEntry {
    short offset;                   /* 0x00 */
    short index;                    /* 0x02 */
    void (*fn)(void *self);         /* 0x04 */
} VTableEntry;

typedef struct StateVTable {
    VTableEntry unk_00[4];
    VTableEntry begin;              /* 0x20 */
    VTableEntry unk_28[4];
    VTableEntry end;                /* 0x48 */
} StateVTable;

typedef struct RushData {
    char pad_00[0x24];
    unsigned char phase;            /* 0x24 */
} RushData;

typedef struct ArenaStateMachine {
    char pad_00[0xC];
    RushData *data;                 /* 0x0C */
} ArenaStateMachine;

typedef struct ArenaRushAttack {
    int unk_00;
    ArenaStateMachine *machine;     /* 0x04 */
    const StateVTable *vtable;      /* 0x08 */
    char pad_0C[0x14];
    struct ArenaRushAttack *nextState;                /* 0x20 */
} ArenaRushAttack;

extern ArenaRushAttack *GetDesiredStateDefault__12StateMachine(ArenaStateMachine *self);

ArenaRushAttack *GetDesiredState__15ArenaRushAttack(ArenaRushAttack *self)
{
    if (self->machine->data->phase == 6) {
        ArenaRushAttack *next;

        if (self->nextState != 0)
            return self->nextState;
        next = GetDesiredStateDefault__12StateMachine(self->machine);
        if (next == self) {
            self->vtable->end.fn((char *)self + self->vtable->end.offset);
            self->vtable->begin.fn((char *)self + self->vtable->begin.offset);
        }
        return next;
    }
    return self;
}
