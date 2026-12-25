/* LOADER_LoadLevelWAD__FPCcb -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the level's archive with the power switch locked, into the shared buffer or
 * into memory of its own. Returns whether that worked.
 */

struct WadHeader;

extern struct WadHeader *g_pLevelWadData;
extern unsigned char *g_pWadBuffer;

extern void MCPI_PowerLock__Fv(void);
extern void MCPI_PowerUnlock__Fv(void);
extern int WAD_Load__FPCcPP10WAD_HEADERPPUc(const char *name, struct WadHeader **archive, unsigned char **buf);

int LOADER_LoadLevelWAD__FPCcb(const char *name, int useBuffer)
{
    int loaded;

    MCPI_PowerLock__Fv();
    if (useBuffer) {
        loaded = WAD_Load__FPCcPP10WAD_HEADERPPUc(name, &g_pLevelWadData, &g_pWadBuffer);
    } else {
        loaded = WAD_Load__FPCcPP10WAD_HEADERPPUc(name, &g_pLevelWadData, 0);
    }
    MCPI_PowerUnlock__Fv();
    return loaded != 0;
}
