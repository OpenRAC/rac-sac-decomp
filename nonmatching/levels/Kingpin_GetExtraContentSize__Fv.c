/* Kingpin_GetExtraContentSize__Fv -- 104 bytes. LEVEL10.REL 0x0EEC90 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x8; 8 of 26 words differ.
 * This is not just scheduling: four descriptor words hold different
 * constants than retail. Retail has 4, 0xC, 0x14 and 8 in words 2 through
 * 5, while the attempt writes 8, 0x14, 4 and 0xC there. The resulting
 * constant loads and store order differ, and the frame and arithmetic tail
 * match. Mismatch class is wrong constants, with scheduling differences
 * following from them.
 *
 * Fills a 7-word descriptor on the stack, calls GetTransientDataExtraSize,
 * then stores the 4-byte-aligned sum of the first word and the returned
 * size into a module-level word and returns it.
 *
 * Reopen with the word 2 to 5 constants corrected to the retail values,
 * then adjust the assignment order; the earlier conclusion that only
 * scheduling differed was based on a wrong reading of the constants.
 */
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L10_0026E0C4;

int Kingpin_GetExtraContentSize__Fv(void)
{
    int desc[7];
    int extra;
    int total;

    desc[6] = 0;
    desc[3] = 0x14;
    desc[0] = 0x14;
    desc[1] = 0x10;
    desc[2] = 8;
    desc[5] = 0xC;
    desc[4] = 4;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L10_0026E0C4 = total;
    return total;
}
