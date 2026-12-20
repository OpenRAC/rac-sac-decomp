/* GemGuard_GetExtraContentSize__Fv -- 84 bytes. LEVEL13.REL 0x0E6CB8 (1 placement).
 *
 * Not a match. Profile sdk991111:-O2 -G0.
 * First difference: body byte 0xA; 5 of 21 words differ.
 * The two small constants for the descriptor land in swapped registers, and
 * the descriptor stores are emitted in a different order from retail, so
 * the first difference appears right at the constant setup and the stores
 * around the call differ. Mismatch class: register allocation combined with
 * store scheduling.
 *
 * Fills a small four-word descriptor, calls the state machine's
 * transient-data size query, then stores the sum of the descriptor's first
 * field and the extra size, rounded up to a multiple of four, into a module
 * word and returns it.
 *
 * Reopen with the descriptor stores written in the order retail emits them
 * (the last element, then the first, then the third, then the second),
 * which the attempt does not currently follow; an aggregate initializer was
 * ruled out because it goes to read-only data.
 */
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L13_0025F1D4;

int GemGuard_GetExtraContentSize__Fv(void)
{
    int desc[4];
    int extra;
    int total;

    desc[3] = 4;
    desc[1] = 1;
    desc[0] = 0x14;
    desc[2] = 0x14;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L13_0025F1D4 = total;
    return total;
}
