/* GLOBALWAD_FindAssetsByName__FPCc14WAD_ASSET_TYPE -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Searches the optional overlay archive by name before the base archive,
 * and falls back to the base archive when the overlay finds nothing.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GLOBALWAD_FindAssetsByType__F14WAD_ASSET_TYPE.c.
 */

struct WadHeader;

struct WadSet {
    unsigned char prefix[0x40];
    int overlayActive;            /* 0x40 */
    unsigned char gap44[0xC];
    struct WadHeader *base;       /* 0x50 */
    unsigned char gap54[8];
    struct WadHeader *overlay;    /* 0x5C */
};

extern struct WadSet *g_pMcpGlobals;
extern void *WAD_FindAssetsByName__FPCc14WAD_ASSET_TYPEP10WAD_HEADER(
    const char *name, int type, struct WadHeader *archive);

void *GLOBALWAD_FindAssetsByName__FPCc14WAD_ASSET_TYPE(const char *name, int type)
{
    void *assets = 0;

    if (g_pMcpGlobals->overlayActive)
        assets = WAD_FindAssetsByName__FPCc14WAD_ASSET_TYPEP10WAD_HEADER(name, type, g_pMcpGlobals->overlay);
    if (!assets)
        assets = WAD_FindAssetsByName__FPCc14WAD_ASSET_TYPEP10WAD_HEADER(name, type, g_pMcpGlobals->base);
    return assets;
}
