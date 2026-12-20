/* LOADER_FindAssetsByType__F14WAD_ASSET_TYPE -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_12A478.c (commit 3470a58cb).
 */

typedef struct WAD_HEADER WAD_HEADER;

extern WAD_HEADER *g_pLevelWadData;
extern char *WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(int type, WAD_HEADER *header);
extern char *GLOBALWAD_FindAssetsByType__F14WAD_ASSET_TYPE(int type);

char *LOADER_FindAssetsByType__F14WAD_ASSET_TYPE(int type)
{
    char *found;

    found = WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(type, g_pLevelWadData);
    if (found == 0)
        found = GLOBALWAD_FindAssetsByType__F14WAD_ASSET_TYPE(type);
    return found;
}
