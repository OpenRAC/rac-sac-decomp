/* GLOBALWAD_FindAssetsInWadBySignature__FP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks an asset up in the player wad (when the location allows it) and then in
 * the level wad, and reports through found_in which of them holds it.
 */

struct WadHeader;

enum {
    WAD_LOCATION_ANY = 0,
    WAD_LOCATION_LEVEL = 1,
    WAD_LOCATION_PLAYER = 2
};

typedef struct McpGlobals {
    char pad_00[0x40];
    int player_wad_ready;           /* 0x40 */
    char pad_44[0xC];
    struct WadHeader *level_wad;    /* 0x50 */
    char pad_54[0x8];
    struct WadHeader *player_wad;   /* 0x5C */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *ptr;
} McpGlobalsRef;

extern McpGlobalsRef g_pMcpGlobals;
extern void *WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(
    unsigned int signature, int type, struct WadHeader *archive);

void *GLOBALWAD_FindAssetsInWadBySignature__FP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID(
    int *found_in, unsigned int signature, int type, int location)
{
    void *assets = 0;

    if (location == WAD_LOCATION_ANY || location == WAD_LOCATION_PLAYER) {
        if (g_pMcpGlobals.ptr->player_wad_ready != 0) {
            assets = WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(
                signature, type, g_pMcpGlobals.ptr->player_wad);
            location = WAD_LOCATION_PLAYER;
        }
    }
    if (assets == 0) {
        assets = WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(
            signature, type, g_pMcpGlobals.ptr->level_wad);
        location = WAD_LOCATION_LEVEL;
    }
    if (assets != 0) {
        *found_in = location;
    }
    return assets;
}
