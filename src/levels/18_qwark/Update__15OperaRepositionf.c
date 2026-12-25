/* Update__15OperaRepositionf -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs one step of the navigation to the chosen point and begins the state
 * again when the navigation leaves a result of zero.
 */

typedef struct VTableEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*fn)(void *self);         /* 0x04 */
} VTableEntry;

typedef struct OperaRepositionVTable {
    VTableEntry entries[4];         /* 0x00 */
    VTableEntry begin;              /* 0x20 */
} OperaRepositionVTable;

typedef struct StateMachine {
    char pad_00[0xC];
    int *result;                    /* 0x0C */
} StateMachine;

typedef struct OperaReposition {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const OperaRepositionVTable *vtable; /* 0x08 */
} OperaReposition;

extern void Update__20BasicNavigateToPointf(OperaReposition *self, float dt);

void Update__15OperaRepositionf(OperaReposition *self, float dt)
{
    int *result = self->machine->result;

    Update__20BasicNavigateToPointf(self, dt);
    if (*result == 0)
        self->vtable->begin.fn((char *)self + self->vtable->begin.delta);
}
