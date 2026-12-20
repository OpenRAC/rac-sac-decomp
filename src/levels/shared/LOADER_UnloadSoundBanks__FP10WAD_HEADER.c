/* LOADER_UnloadSoundBanks__FP10WAD_HEADER -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unloads every sound bank listed in the level's WAD header and then every
 * sound bank in the global WAD, walking each asset list by type.
 */

typedef struct WAD_HEADER WAD_HEADER;

extern char *WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(int type, WAD_HEADER *header);
extern char *GLOBALWAD_FindAssetsByType__F14WAD_ASSET_TYPE(int type);
extern char *WAD_NextAssetByType__FP15WAD_FILE_HEADER(char *object);
extern int LLSOUND_UnloadBank__FUi(int bank);

void LOADER_UnloadSoundBanks__FP10WAD_HEADER(WAD_HEADER *header)
{
    char *asset = WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(4, header);

    while (asset != 0) {
        LLSOUND_UnloadBank__FUi(*(int *)asset);
        asset = WAD_NextAssetByType__FP15WAD_FILE_HEADER(asset);
    }

    asset = GLOBALWAD_FindAssetsByType__F14WAD_ASSET_TYPE(4);
    while (asset != 0) {
        LLSOUND_UnloadBank__FUi(*(int *)asset);
        asset = WAD_NextAssetByType__FP15WAD_FILE_HEADER(asset);
    }
}
