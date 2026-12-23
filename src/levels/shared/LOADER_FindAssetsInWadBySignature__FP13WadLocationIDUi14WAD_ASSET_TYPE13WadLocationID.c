/* LOADER_FindAssetsInWadBySignature__FP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID
 * -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for an asset in the level archive when the caller accepts it, then in
 * the global one, and stores the location where it was found.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_12A508.c.
 */

typedef struct WAD_HEADER WAD_HEADER;
typedef struct WAD_FILE_HEADER WAD_FILE_HEADER;

extern WAD_HEADER *g_pLevelWadData;
extern WAD_FILE_HEADER *WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(unsigned int signature, int type, WAD_HEADER *bank);
extern WAD_FILE_HEADER *GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(
    unsigned int signature, int type);

WAD_FILE_HEADER * LOADER_FindAssetsInWadBySignature__FP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID(int *location, unsigned int signature, int type, int preferred_location)
{
    WAD_FILE_HEADER *asset = 0;

    if (preferred_location == 0 || preferred_location == 3) {
        asset = WAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPEP10WAD_HEADER(signature, type, g_pLevelWadData);
        preferred_location = 3;
    }
    if (asset != 0) {
        *location = preferred_location;
    } else {
        asset = GLOBALWAD_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(signature, type);
        preferred_location = 1;
        if (asset != 0)
            *location = preferred_location;
    }
    return asset;
}
