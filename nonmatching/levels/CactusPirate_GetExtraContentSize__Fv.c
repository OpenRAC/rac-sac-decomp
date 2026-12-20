/* CactusPirate_GetExtraContentSize__Fv -- 112 bytes. LEVEL27.REL 0x0BE0A0 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x18; 7 of 28 words differ.
 * The compiled code emits the same ten descriptor stores as retail, but in
 * a different sequence, so from the first differing store onward each
 * position in the sequence writes a different slot. Mismatch class:
 * instruction scheduling of the descriptor stores.
 *
 * Fills a ten-word descriptor on the stack, asks the state machine for its
 * extra transient data size, and stores the four-byte-aligned total into a
 * module word, which it also returns.
 *
 * Reopen when the sibling function that fills an identical descriptor is
 * available, or by declaring a typed struct with an initialiser list, so
 * the store order follows the real field order instead of a hand-shuffled
 * one.
 */
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L27_0020B4B0;

int CactusPirate_GetExtraContentSize__Fv(void)
{
    int desc[10];
    int extra;
    int total;

    desc[2] = 8;
    desc[0] = 0x14;
    desc[7] = 0x10;
    desc[5] = 2;
    desc[6] = 8;
    desc[9] = 0x10;
    desc[1] = 0x14;
    desc[4] = 8;
    desc[3] = 0;
    desc[8] = 0;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L27_0020B4B0 = total;
    return total;
}
