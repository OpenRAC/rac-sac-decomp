/* GBMidge_GetExtraContentSize__Fv -- 104 bytes. LEVEL20.REL 0x0D3EF8 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x6; 8 of 26 words differ.
 * Frame size and saved registers match. The small constants 4 and 20 are
 * held in swapped temporaries, and the descriptor stores are emitted in a
 * different order than retail (retail writes the 20 first, then the 200
 * pair, then the 4s, with the zero in the call delay slot). Class: register
 * allocation and store scheduling.
 *
 * Fills a seven-word descriptor on the stack, calls the state-machine
 * transient-data size query, then stores the 4-byte-aligned sum of the
 * first descriptor field and the returned size into a module word and
 * returns it.
 *
 * Reopen by writing the seven descriptor elements in the order retail
 * stores them: the element holding the 20 first, then the two elements
 * holding 200, then the three elements holding 4, with the zero element
 * last. Check whether a brace-initialised local array or struct with the
 * same field order reproduces the store order, since the compiler may still
 * reorder independent stores.
 */
extern int GetTransientDataExtraSize__12StateMachine(void);
extern int D_L20_00206AF0;

int GBMidge_GetExtraContentSize__Fv(void)
{
    int desc[7];
    int extra;
    int total;
    int *out;

    out = &D_L20_00206AF0;
    desc[1] = 4;
    desc[3] = 0x14;
    desc[0] = 0xC8;
    desc[5] = 0xC8;
    desc[4] = 4;
    desc[2] = 4;
    desc[6] = 0;
    extra = GetTransientDataExtraSize__12StateMachine();
    total = (desc[0] + extra + 3) & -4;
    *out = total;
    return total;
}
