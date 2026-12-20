/* LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_12A4B8.c (commit 3470a58cb).
 */

extern void *g_pLevelWadData;
extern void *WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(unsigned int signature, int type, void *header);
extern void *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type);

void *LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type)
{
    void *result = WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(signature, type, g_pLevelWadData);

    if (result == 0) {
        result = GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(signature, type);
    }
    return result;
}
