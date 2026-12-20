/* ExecuteCallbacks__13ApePs2MemHeap14ApeMemCBReason -- 120 bytes. FE.REL 0x0A9770 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x12; 8 of 30 words differ.
 * The self pointer and the loop index are in each other's saved registers
 * compared with retail, so the setup, the count reloads and the index
 * increment all differ while the loop structure is identical. Mismatch
 * class: register allocation of saved registers.
 *
 * Runs every registered memory-heap callback: for each non-null function in
 * the heap's callback table it calls it with its stored argument and the
 * given reason.
 *
 * Reopen with the index declared after the entry pointer, or with the loop
 * written as a for statement, to flip which variable is assigned the lower
 * saved register.
 */
struct ApeMemCB {
    void (*fn)(void *arg, int reason);
    void *arg;
};

struct ApePs2MemHeap {
    char pad_00[0xD];
    unsigned char numCallbacks;
    char pad_0E[2];
    struct ApeMemCB callbacks[1];
};

void ExecuteCallbacks__13ApePs2MemHeap14ApeMemCBReason(struct ApePs2MemHeap *self, int reason)
{
    unsigned int i = 0;
    struct ApeMemCB *cb = self->callbacks;

    if (self->numCallbacks) {
        do {
            if (cb->fn) {
                cb->fn(cb->arg, reason);
            }
            i++;
            cb++;
        } while (i < self->numCallbacks);
    }
}
