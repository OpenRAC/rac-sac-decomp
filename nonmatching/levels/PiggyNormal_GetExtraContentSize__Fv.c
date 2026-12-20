/* PiggyNormal_GetExtraContentSize__Fv -- 100 bytes. LEVEL3.REL 0x1042F0 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 4 of 25 words differ.
 * Instructions and constants match, but the order of the first four
 * descriptor stores differs: retail writes words 0 through 3 in ascending
 * order, while the compiler emits word 3 first and then the others.
 * Instruction scheduling (store ordering) mismatch.
 *
 * Fills an eight-word descriptor on the stack, calls the state machine's
 * transient-data extra-size query, adds the descriptor's first word, rounds
 * up to a multiple of four, stores the result into a module-level word and
 * returns it.
 *
 * Reopen with the descriptor as a struct with named members or an
 * initializer list, or with words 0 to 3 assigned consecutively before the
 * rest, since the existing interleaved assignment order has not produced
 * ascending stores under either profile tried.
 */
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L03_00295EB4;

int PiggyNormal_GetExtraContentSize__Fv(void)
{
    int desc[8];
    int extra;
    int total;

    desc[0] = 0x18;
    desc[7] = 1;
    desc[1] = 0x18;
    desc[4] = 0xC;
    desc[2] = 0x18;
    desc[3] = 0x18;
    desc[5] = 0;
    desc[6] = 0;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L03_00295EB4 = total;
    return total;
}
