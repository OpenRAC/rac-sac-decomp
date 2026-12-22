/* LOADER_LoadSoundBanks__FP10WAD_HEADER -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the sound banks of a level's WAD, then the ones of the global WAD, when the sound
 * system runs.
 */

struct WAD_HEADER;
struct WAD_FILE_HEADER;

typedef enum WAD_ASSET_TYPE {
    WAD_ASSET_SOUND_BANK = 4
} WAD_ASSET_TYPE;

extern int SOUND_IsUp__Fv(void);

extern struct WAD_FILE_HEADER *WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(
    WAD_ASSET_TYPE type, struct WAD_HEADER *wad);

extern struct WAD_FILE_HEADER *GLOBALWAD_FindAssetsByType__F14WAD_ASSET_TYPE(WAD_ASSET_TYPE type);

extern struct WAD_FILE_HEADER *WAD_NextAssetByType__FP15WAD_FILE_HEADER(
    struct WAD_FILE_HEADER *asset);

extern void LLSOUND_LoadBank__FP15WAD_FILE_HEADER(struct WAD_FILE_HEADER *asset);

void LOADER_LoadSoundBanks__FP10WAD_HEADER(struct WAD_HEADER *wad)
{
    struct WAD_FILE_HEADER *bank;

    if (!SOUND_IsUp__Fv())
        return;
    for (bank = WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(WAD_ASSET_SOUND_BANK, wad);
         bank != 0; bank = WAD_NextAssetByType__FP15WAD_FILE_HEADER(bank))
        LLSOUND_LoadBank__FP15WAD_FILE_HEADER(bank);
    for (bank = GLOBALWAD_FindAssetsByType__F14WAD_ASSET_TYPE(WAD_ASSET_SOUND_BANK); bank != 0;
         bank = WAD_NextAssetByType__FP15WAD_FILE_HEADER(bank))
        LLSOUND_LoadBank__FP15WAD_FILE_HEADER(bank);
}
