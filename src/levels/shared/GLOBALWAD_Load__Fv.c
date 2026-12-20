/* GLOBALWAD_Load__Fv -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the base WAD archive named by the global MCP data and, on success,
 * loads the sound banks it references.
 */

struct WadHeader;

struct WadSet {
    unsigned char prefix[0x50];   /* 0x00 */
    struct WadHeader *base;       /* 0x50 */
};

extern struct WadSet *g_pMcpGlobals;
extern char D_FE_00124FF0[];
extern int WAD_Load__FPCcPP10WAD_HEADERPPUc(const char *name, struct WadHeader **archive, unsigned char **buf);
extern void LOADER_LoadSoundBanks__FP10WAD_HEADER(struct WadHeader *archive);

int GLOBALWAD_Load__Fv(void)
{
    if (!WAD_Load__FPCcPP10WAD_HEADERPPUc(D_FE_00124FF0, &g_pMcpGlobals->base, 0)) {
        return 0;
    }
    LOADER_LoadSoundBanks__FP10WAD_HEADER(g_pMcpGlobals->base);
    return 1;
}
