/* CasinoTourist_GetExtraContentSize__Fv -- 92 bytes. LEVEL13.REL 0x0C3A50 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x10; 6 of 23 words differ.
 * Prologue and the first store match. The compiler then moves the store of
 * the seventh descriptor word ahead of the store of the first word, while
 * retail keeps source order for all eight descriptor stores. Values and
 * registers are identical; this is a scheduling mismatch in the store
 * sequence.
 *
 * Fills a small eight-word descriptor on the stack, calls the state
 * machine's transient-data size query, then stores and returns the
 * four-byte-aligned sum of the first descriptor word and that size.
 *
 * Reopen with the descriptor built as a named struct or through a different
 * initialization form (for example grouping the two nonzero tail words
 * differently, or assigning through a pointer), and compare against the
 * source this was adapted from.
 */
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L13_0025E330;

int CasinoTourist_GetExtraContentSize__Fv(void)
{
    int desc[8];
    int extra;
    int total;

    desc[1] = 0;
    desc[0] = 4;
    desc[2] = 0;
    desc[3] = 0;
    desc[4] = 0;
    desc[5] = 4;
    desc[6] = 4;
    desc[7] = 0;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L13_0025E330 = total;
    return total;
}
