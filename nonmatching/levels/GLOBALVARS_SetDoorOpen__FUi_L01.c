/* GLOBALVARS_SetDoorOpen__FUi -- 96 bytes. LEVEL1.REL 0x0376D0 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x5; 7 of 24 words differ.
 * The second loop matches. In the first (search) loop retail keeps the
 * index in one register and the table pointer in another, the attempt has
 * them the other way round, so the load base, the equality compare operand
 * order, and the increments differ. Mismatch class: register allocation.
 *
 * Records a door id in a 64-slot door table: returns early if the id is
 * already present, otherwise stores it in the first empty slot.
 *
 * Reopen with the search loop rewritten to walk an end pointer (table base
 * up to table base plus sixty-four elements) instead of counting an index,
 * which removes the index variable from the first loop entirely and changes
 * which value gets the lower-numbered temporary.
 */
extern unsigned int D_L01_002535B8[];

void GLOBALVARS_SetDoorOpen__FUi(unsigned int id)
{
    unsigned int *p;
    unsigned int i;

    i = 0;
    p = D_L01_002535B8;
    while (i < 0x40) {
        if (*p == id) {
            return;
        }
        p++;
        i++;
    }
    for (i = 0; i < 0x40; i++) {
        if (D_L01_002535B8[i] == 0) {
            D_L01_002535B8[i] = id;
            return;
        }
    }
}
