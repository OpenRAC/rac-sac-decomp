/* GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the memory of a map slot to a caller that fills it, so the map has to be
 * loaded again. Only the first two slots have a buffer.
 */

extern unsigned char GAMEMAP_g_Memory[];
extern unsigned char D_FE_000FB7FF;
extern void GAMEMAP_SetMapTexturesToDirty__Fv(void);

static __inline__ int IsPastLastBuffer(int slot)
{
    return slot >= 2;
}

void *GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(int slot)
{
    if (IsPastLastBuffer(slot))
        return 0;
    GAMEMAP_SetMapTexturesToDirty__Fv();
    D_FE_000FB7FF = 1;
    return GAMEMAP_g_Memory;
}
