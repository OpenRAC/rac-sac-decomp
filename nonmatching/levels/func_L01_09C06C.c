/* func_L01_09C06C -- 48 bytes. LEVEL1.REL 0x09C06C (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 4 of 12 words differ. The compiled body
 * is 56 bytes.
 * The attempt aligns the loop head with a nop and keeps the return-1 path
 * inline, giving a longer body than retail. Retail has no nop and its match
 * branch jumps backwards out of the function to a shared return-1 tail
 * located elsewhere. Mismatch class: branch layout and alignment (unit
 * boundary involving a shared tail).
 *
 * Searches an eight-entry table for a value passed as the second argument
 * and returns 1 if it is found, otherwise 0.
 *
 * Reopen when the code that the retail branch targets (a shared return-1
 * tail outside this unit) is identified, since the match may depend on that
 * tail being a separate piece of an adjacent function.
 */
extern int D_L01_0025EEE0[];

int func_L01_09C06C(void *unused, int value)
{
    unsigned int i = 0;
    int *e = D_L01_0025EEE0;

    do {
        if (*e == value)
            return 1;
        i++;
        e++;
    } while (i < 8);
    return 0;
}
