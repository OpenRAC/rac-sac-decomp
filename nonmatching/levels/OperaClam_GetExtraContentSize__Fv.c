/* OperaClam_GetExtraContentSize__Fv -- 96 bytes. LEVEL18.REL 0x0C96A8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x8; 8 of 24 words differ.
 * The instruction set is the same as retail, but the three small constants
 * (0x20, 4 and 0x14) are loaded into different registers than retail uses,
 * and the descriptor stores are emitted in a different order and with
 * different register sources. This is a combined register allocation and
 * instruction scheduling mismatch, starting in the constant setup before
 * the call.
 *
 * Builds a small six-word descriptor on the stack, calls the state
 * machine's transient-data extra-size query, adds the descriptor's first
 * word to the result, rounds up to a multiple of four, stores that into a
 * module-level word and returns it.
 *
 * Reopen with the descriptor declared as a struct with named fields (or
 * filled by an initializer) rather than an indexed array assigned in a
 * hand-picked order. The assignment order has already been varied,
 * including a full permutation sweep, without an exact result, so the
 * declaration form is the variable not yet tried.
 */
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L18_002141F4;

int OperaClam_GetExtraContentSize__Fv(void)
{
    int desc[6];
    int extra;
    int total;

    desc[2] = 4;
    desc[3] = 0x14;
    desc[0] = 0x24;
    desc[5] = 0x24;
    desc[1] = 0x20;
    desc[4] = 0;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L18_002141F4 = total;
    return total;
}
