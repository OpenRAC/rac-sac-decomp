/* LogicsStartMemCardAutoSave__14MemCardManagerb -- 116 bytes. FE.REL 0x022E80 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 6 of 29 words differ.
 * Both queueing paths, the stack temporaries and the return match. The
 * first early-return test differs: retail turns the list-full comparison
 * into a value (inverting the less-than result) and branches on it before
 * checking the slot, while the compiled code branches directly on the
 * comparison and reorders the blocks. Mismatch class is branch layout.
 *
 * Queues an auto-save request on the memory card manager's state list:
 * returns 0 if the list is full or the auto-save slot is disabled,
 * otherwise queues state 0x21 or 0x20 depending on the flag and returns 1.
 *
 * Reopen with the full test written as a separate predicate evaluated into
 * a value before the slot test, for example an inline is-full helper on the
 * list, and with evidence of how the list's own class expresses fullness.
 */
typedef struct MemCardManager MemCardManager;

extern int AddElement__t12ApeFixedList1Z10MCMgrStateRC10MCMgrState(void *list, const int *state);

int LogicsStartMemCardAutoSave__14MemCardManagerb(MemCardManager *self, int flag)
{
    char *list = (char *)self + 0x6F4;
    int stateOn;
    int stateOff;

    if (*(int *)(list + 0x10) >= *(int *)(list + 0x18) || *(int *)((char *)self + 0x6E0) == -1) {
        return 0;
    }
    if (flag) {
        stateOn = 0x21;
        AddElement__t12ApeFixedList1Z10MCMgrStateRC10MCMgrState(list, &stateOn);
    } else {
        stateOff = 0x20;
        AddElement__t12ApeFixedList1Z10MCMgrStateRC10MCMgrState(list, &stateOff);
    }
    return 1;
}
