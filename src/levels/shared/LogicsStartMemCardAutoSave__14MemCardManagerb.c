/* LogicsStartMemCardAutoSave__14MemCardManagerb -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues an automatic save on the manager's list of states: 0x21 when it is
 * forced, 0x20 otherwise. Returns 0 when the list is full or no slot is in use.
 */
typedef int MCMgrState;

typedef struct MCMgrStateList {
    MCMgrState elements[4];         /* 0x00 */
    int count;                      /* 0x10 */
    int field_14;                   /* 0x14 */
    int capacity;                   /* 0x18 */
} MCMgrStateList;

typedef struct MemCardManager {
    char pad_00[0x6E0];
    int slot;                       /* 0x6E0 */
    char pad_6E4[0x10];
    MCMgrStateList states;          /* 0x6F4 */
} MemCardManager;

extern int AddElement__t12ApeFixedList1Z10MCMgrStateRC10MCMgrState(MCMgrStateList *self, const MCMgrState *state);

static __inline__ int IsFull(const MCMgrStateList *self)
{
    return self->count >= self->capacity;
}

static __inline__ void AddState(MCMgrStateList *self, MCMgrState state)
{
    AddElement__t12ApeFixedList1Z10MCMgrStateRC10MCMgrState(self, &state);
}

int LogicsStartMemCardAutoSave__14MemCardManagerb(MemCardManager *self, int force)
{
    if (IsFull(&self->states)) {
        return 0;
    }
    if (self->slot == -1) {
        return 0;
    }
    if (force) {
        AddState(&self->states, 0x21);
    } else {
        AddState(&self->states, 0x20);
    }
    return 1;
}
