/* LogicsStartMemCardFirstCheck__14MemCardManager -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the state that starts the first check of the memory card.
 * Returns whether the state list had room for it.
 */

typedef struct MCMgrState {
    int state;
    int params[3];
} MCMgrState;

typedef struct StateFixedList {
    char pad_00[0x10];
    int count;                      /* 0x10 */
    int unk_14;
    int capacity;                   /* 0x18 */
    MCMgrState *entries;            /* 0x1C */
    unsigned char owned;            /* 0x20 */
} StateFixedList;

typedef struct MemCardManager {
    char pad_00[0x6F4];
    StateFixedList states;          /* 0x6F4 */
} MemCardManager;

extern int AddElement__t12ApeFixedList1Z10MCMgrStateRC10MCMgrState(StateFixedList *list, const MCMgrState *element);

static __inline__ int IsFull(const StateFixedList *list)
{
    return list->count >= list->capacity;
}

int LogicsStartMemCardFirstCheck__14MemCardManager(MemCardManager *self)
{
    MCMgrState next;

    if (IsFull(&self->states))
        return 0;
    next.state = 4;
    AddElement__t12ApeFixedList1Z10MCMgrStateRC10MCMgrState(&self->states, &next);
    return 1;
}
