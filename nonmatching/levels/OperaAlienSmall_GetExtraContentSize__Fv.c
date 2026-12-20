/* OperaAlienSmall_GetExtraContentSize__Fv -- 100 bytes. LEVEL18.REL 0x0C7568 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xC; 6 of 25 words differ.
 * The constants 0x10 and 0x20 are materialized in swapped registers
 * compared with retail, and the descriptor stores are emitted in a
 * different order. Each value still lands in the same slot. This is
 * register assignment plus store scheduling.
 *
 * Fills a seven-word descriptor on the stack, calls the transient data size
 * query, then stores the 4-byte-aligned sum of the first descriptor word
 * and the extra size into a module word and returns it.
 *
 * Reopen with the descriptor modeled as a struct whose field order follows
 * retail's store order, or with the two constants derived from named
 * fields, to control which temporary each lands in.
 */
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L18_00214100;

int OperaAlienSmall_GetExtraContentSize__Fv(void)
{
    int desc[7];
    int extra;
    int total;

    desc[2] = 0x14;
    desc[3] = 0x14;
    desc[0] = 0x24;
    desc[6] = 0x10;
    desc[5] = 0x24;
    desc[1] = 0x20;
    desc[4] = 0;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L18_00214100 = total;
    return total;
}
