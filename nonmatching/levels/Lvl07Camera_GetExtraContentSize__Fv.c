/* Lvl07Camera_GetExtraContentSize__Fv -- 76 bytes. LEVEL1.REL 0x0EEED0 (3 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x10; 3 of 19 words differ.
 * Instruction scheduling of the descriptor stores. Retail stores the
 * constant into word 0 before word 2 and puts the last zero store in the
 * delay slot of the call. The attempt stores word 2 first, then the zero
 * word, and puts the word 0 store in the delay slot. The arithmetic,
 * alignment, global store and return all match.
 *
 * Fills a four-word descriptor on the stack, calls the state machine's
 * transient-data size routine, then stores the 4-byte-aligned sum of the
 * first descriptor word and the extra size into a module-level word. It
 * returns that value.
 *
 * Reopen after reading the source of the sibling
 * Jack_GetExtraContentSize__Fv, which compiles exactly under the default
 * profile and differs only in its constants. Compare how it declares and
 * fills the descriptor (a struct with named fields, an initializer, or a
 * different local order), since plain array assignments in many orders did
 * not move the stores.
 */
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L01_0026C4D8;

int Lvl07Camera_GetExtraContentSize__Fv(void)
{
    int desc[4];
    int extra;
    int total;

    desc[1] = 0;
    desc[3] = 0;
    desc[0] = 0x1C;
    desc[2] = 0x1C;

    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    D_L01_0026C4D8 = total;
    return total;
}
