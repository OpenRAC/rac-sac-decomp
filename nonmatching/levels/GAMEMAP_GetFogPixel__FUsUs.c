/* GAMEMAP_GetFogPixel__FUsUs -- 136 bytes. FE.REL 0x03A548 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x44; 5 of 34 words differ.
 * Everything up to the index computation matches. Retail builds the bitmap
 * base address early, before the shift of x, and forms the final address
 * with the index as the first source of the add. The attempt builds the
 * base later, in a different register, so at the final add the index and
 * the base sit in the opposite registers from retail, although the index is
 * still the first source. This is register allocation plus scheduling of
 * the base address materialisation.
 *
 * Returns one bit of the 1-bit fog bitmap (64 bytes per row, x/8 within the
 * row). It returns 0 when the map is not valid or either coordinate exceeds
 * 0x200.
 *
 * Reopen with the bitmap base captured in a local pointer before the row
 * and column indices are computed, or with a single unsigned short index
 * expression, to see whether the base address gets hoisted ahead of the
 * shift as in retail.
 */
extern unsigned char D_FE_001B2AC0[];
extern int GAMEMAP_IsMapValid__Fv(void);

int GAMEMAP_GetFogPixel__FUsUs(unsigned short x, unsigned short y)
{
    int bit;
    unsigned char mask;

    if (GAMEMAP_IsMapValid__Fv() == 0 || x > 0x200 || y > 0x200)
        return 0;
    y = y * 64;
    bit = 7 - (x & 7);
    x = x >> 3;
    mask = 1 << bit;
    return (D_FE_001B2AC0[y + x] & mask) >> bit;
}
