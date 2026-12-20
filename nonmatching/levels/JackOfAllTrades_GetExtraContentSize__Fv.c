/* JackOfAllTrades_GetExtraContentSize__Fv -- 120 bytes. LEVEL11.REL 0x0F0100 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 8 of 30 words differ.
 * Every constant, the stack frame, the call and the arithmetic tail match
 * retail. Only the order in which the eleven descriptor words are written
 * to the stack differs: the compiler emits them in a different sequence, so
 * a block of stores in the middle is permuted. Mismatch class is
 * instruction scheduling of independent stores.
 *
 * Fills an 11-word descriptor on the stack, calls
 * GetTransientDataExtraSize, then stores the 4-byte-aligned sum of the
 * first descriptor word and the returned extra size into a module-level
 * word and returns it.
 *
 * Reopen with the descriptor assignments rewritten so the stores fall in
 * the retail order (word indices 8, 9, 0, 3, 7, 10, 1, 2, 4, 5, 6), then
 * re-measure. The compiled store order does not currently follow the source
 * order, so the rewrite is a test rather than a known fix.
 */
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L11_00284EB0;

int JackOfAllTrades_GetExtraContentSize__Fv(void)
{
    int desc[11];
    int extra;
    int total;

    desc[0] = 0x64;
    desc[3] = 0x64;
    desc[7] = 4;
    desc[10] = 0x14;
    desc[8] = 0x30;
    desc[9] = 0x34;
    desc[1] = 0;
    desc[2] = 0;
    desc[4] = 0x14;
    desc[5] = 0;
    desc[6] = 0;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L11_00284EB0 = total;
    return total;
}
