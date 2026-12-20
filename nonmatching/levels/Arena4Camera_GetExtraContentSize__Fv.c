/* Arena4Camera_GetExtraContentSize__Fv -- 88 bytes. LEVEL21.REL 0x0BACC8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x8; 6 of 22 words differ.
 * The compiler loads the two small constants into the opposite registers
 * from retail and emits the descriptor stores in a different order, even
 * though the source assigns the fields in retail's order. The mismatch is
 * store scheduling combined with constant register assignment.
 *
 * Fills a five-word descriptor on the stack, calls the transient data
 * extra-size query, rounds the first descriptor field plus the extra size
 * up to a multiple of four, stores the result into a module word, and
 * returns it.
 *
 * Reopen with an initialized-array or struct form for the descriptor, or a
 * different assignment order such as filling the repeated 0x20 field
 * adjacent to each other, since the scheduler is reordering the written
 * stores.
 */
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L21_0028D100;

int Arena4Camera_GetExtraContentSize__Fv(void)
{
    int desc[5];
    int extra;
    int total;

    desc[4] = 0xC;
    desc[0] = 0x20;
    desc[3] = 0x20;
    desc[2] = 0x1C;
    desc[1] = 0;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L21_0028D100 = total;
    return total;
}
