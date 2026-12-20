/* Nefarious_GetExtraContentSize__Fv -- 96 bytes. LEVEL30.REL 0x0EF208 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x8; 8 of 24 words differ.
 * The constants have the right values but are loaded into different
 * registers than in retail, and the descriptor stores are issued in a
 * different order. Each value still lands in the same slot. This is
 * register assignment plus store scheduling.
 *
 * Fills a six-word descriptor on the stack, calls the state-machine
 * transient data size query, then stores the 4-byte-aligned sum of the
 * first descriptor word and the extra size into a module word and returns
 * it.
 *
 * Reopen with the descriptor initialized by a different statement order
 * derived from the stack offsets in retail (the stores there follow slot
 * order for some entries), or with the descriptor declared as a struct with
 * named fields, to fix which constant gets which temp.
 */
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L30_0025DE80;

int Nefarious_GetExtraContentSize__Fv(void)
{
    int desc[6];
    int extra;
    int total;

    desc[0] = 0x1A68;
    desc[3] = 0x10;
    desc[5] = 0x1C;
    desc[1] = 0x1A68;
    desc[2] = 0x30;
    desc[4] = 0;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L30_0025DE80 = total;
    return total;
}
