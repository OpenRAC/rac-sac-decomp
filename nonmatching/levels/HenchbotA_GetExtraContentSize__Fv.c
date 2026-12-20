/* HenchbotA_GetExtraContentSize__Fv -- 108 bytes. LEVEL4.REL 0x0F47D8 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x6; 7 of 27 words differ.
 * The call, the aligned sum and the final store all match. The constants
 * 0x10 and 4 used in the descriptor stores are held in swapped registers
 * compared with retail, and the descriptor stores are emitted in a
 * different order, with the 4 stored much earlier in the compiled code.
 * Mismatch class is register allocation with store scheduling.
 *
 * Fills a ten-word descriptor on the stack with constants, asks the state
 * machine for its transient data size, then stores the four-byte-aligned
 * sum of the descriptor's first word and that size in a module-level word
 * and returns it.
 *
 * Reopen with the descriptor assignments written in retail's store order
 * (the 0xC, the four 0x10 values, then the 4, then the zeros), or as a
 * struct with named fields initialised in that order; the sibling function
 * from another level that uses the same descriptor pattern would confirm
 * the original field order.
 */
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L04_00289DB0;

int HenchbotA_GetExtraContentSize__Fv(void)
{
    int desc[10];
    int extra;
    int total;

    desc[0] = 0x10;
    desc[3] = 0xC;
    desc[2] = 0x10;
    desc[6] = 0x10;
    desc[9] = 0x10;
    desc[1] = 4;
    desc[4] = 0;
    desc[5] = 0;
    desc[7] = 0;
    desc[8] = 0;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L04_00289DB0 = total;
    return total;
}
