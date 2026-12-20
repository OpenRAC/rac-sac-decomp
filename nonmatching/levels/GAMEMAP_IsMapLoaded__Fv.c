/* GAMEMAP_IsMapLoaded__Fv -- 68 bytes. FE.REL 0x039448 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x18; 5 of 17 words differ. The compiled body
 * is 64 bytes.
 * The two early-exit branches and the comparison logic match, but retail
 * computes the last comparison into a temporary and then copies it into the
 * result register, one instruction longer, which shifts the two branch
 * distances. The attempt writes the comparison straight into the result
 * register. Class: register allocation, with a one-instruction size
 * difference.
 *
 * Reports whether both map slots hold a loaded map: two ints in the map
 * memory block must differ from -1 and a fixed address in the level module
 * must also differ from -1.
 *
 * Reopen with the final operand declared as a function symbol or as a
 * differently typed extern (so the compare is not a plain array-address
 * cast), or when a sibling function with the same slot check shows the
 * original return expression.
 */
struct GAMEMAP_Memory {
    char pad_00000[0x40320];
    int slot0;  /* 0x40320 */
    int slot1;  /* 0x40324 */
};

extern struct GAMEMAP_Memory GAMEMAP_g_Memory;
extern char D_FE_00164FA0[];

int GAMEMAP_IsMapLoaded__Fv(void)
{
    int result = 0;

    if (GAMEMAP_g_Memory.slot0 != -1 && GAMEMAP_g_Memory.slot1 != -1)
        result = (int)D_FE_00164FA0 != -1;
    return result;
}
