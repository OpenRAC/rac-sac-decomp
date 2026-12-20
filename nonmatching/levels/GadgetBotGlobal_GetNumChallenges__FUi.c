/* GadgetBotGlobal_GetNumChallenges__FUi -- 72 bytes. LEVEL1.REL 0x1631B0 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1E; 5 of 18 words differ.
 * The attempt folds the field offset into the table base address (so the
 * relocation targets a base shifted by the field offset), while retail
 * keeps the table base unfolded and applies the offset in the load. The
 * constant entry size and the table base also sit in swapped registers.
 * Mismatch class: constant folding of the address plus register allocation.
 *
 * Looks up the current challenge index and returns the count stored in that
 * entry of a table of fixed-size records, or zero when the index is the
 * none value.
 *
 * Reopen with the table declared as an array of a typed record and the
 * count read as a named member of the indexed element, so the member offset
 * stays in the load instruction rather than being merged into the symbol
 * address.
 */
extern int func_L01_1633F0(void);
extern char D_L01_002B4ED0[];

int GadgetBotGlobal_GetNumChallenges__FUi(unsigned int unused)
{
    int index = func_L01_1633F0();

    if (index == -1) {
        return 0;
    }
    return *(int *)(D_L01_002B4ED0 + index * 0x24 + 0x0C);
}
