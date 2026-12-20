/* GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER -- 68 bytes. FE.REL 0x038F50 (31 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement,
 * but only through a construct the rules do not accept:
 * dummy value / steering local: `int invalid = slot >= 2; if (invalid)
 * return 0;` (lines about 14-17).
 *
 * Returns the map memory for the low buffer slots after marking the map
 * textures dirty, or null otherwise.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
extern char GAMEMAP_g_Memory[];
extern unsigned char D_FE_000FB7FF;

extern void GAMEMAP_SetMapTexturesToDirty__Fv(void);

void *GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(int slot)
{
    int invalid = slot >= 2;

    if (invalid)
        return 0;
    GAMEMAP_SetMapTexturesToDirty__Fv();
    D_FE_000FB7FF = 1;
    return GAMEMAP_g_Memory;
}
