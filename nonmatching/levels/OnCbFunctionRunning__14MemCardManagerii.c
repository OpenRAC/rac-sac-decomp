/* OnCbFunctionRunning__14MemCardManagerii -- 92 bytes. FE.REL 0x022BE0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x19; 6 of 23 words differ.
 * Retail reuses the dead second-argument register for the slot offset and
 * branches with a plain branch whose delay slot holds the pointer add,
 * while the compiled code uses another temporary for the offset and a
 * branch-likely. This is a register choice and branch form mismatch
 * affecting the first multiply onward.
 *
 * Runs the callback of the manager's current task slot, and calls the
 * task-failed handler when the callback reports failure. Nothing happens
 * when the slot has no callback.
 *
 * Reopen with the callback test structured so the slot address is only
 * computed after the null test, for example loading the callback pointer
 * first and passing the slot as a computed argument expression, to avoid
 * the branch-likely.
 */
typedef struct MemCardManager {
    unsigned char pad_00[0x318]; /* 0x00 */
    int count;                   /* 0x318 */
} MemCardManager;

typedef struct MemCardTaskRec {
    unsigned char pad_00[0x8];   /* 0x00 */
    int (*run)(int arg, void *data);   /* 0x08 */
} MemCardTaskRec;

extern void OnTaskFailed__14MemCardManager(MemCardManager *self);

void OnCbFunctionRunning__14MemCardManagerii(MemCardManager *self, int offset, int arg)
{
    MemCardTaskRec *task;
    unsigned char *slot;

    offset = self->count * 68;
    task = *(MemCardTaskRec **)((unsigned char *)self + offset + 0xF4);
    slot = (unsigned char *)self + offset;
    if (task->run == 0) {
        return;
    }
    if (task->run(arg, slot + 0xF8) == 0) {
        OnTaskFailed__14MemCardManager(self);
    }
}
