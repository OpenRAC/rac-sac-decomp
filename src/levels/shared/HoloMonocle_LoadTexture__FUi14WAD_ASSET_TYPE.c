/* HoloMonocle_LoadTexture__FUi14WAD_ASSET_TYPE -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the loader for a texture and always returns an invalid id.
 * The result of the asset search is dropped.
 */

extern void *LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(unsigned int signature, int type);

unsigned int HoloMonocle_LoadTexture__FUi14WAD_ASSET_TYPE(unsigned int signature, int type)
{
    LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(signature, type);
    return 0xFFFFFFFF;
}
