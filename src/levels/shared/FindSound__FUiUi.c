/* FindSound__FUiUi -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up a sound of a bank and returns its handle, or the null handle when
 * the sound is not loaded.
 */

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern int LLSOUND_GetSoundPointer__FUiUiR18SOUND_ASSET_HANDLE(unsigned int bank, unsigned int id, SOUND_ASSET_HANDLE *handle);
extern SOUND_ASSET_HANDLE G_nullSoundAssetHandle;

SOUND_ASSET_HANDLE *FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE handle;

    handle.word_00 = 0;
    handle.word_04 = 0xFFFFFFFF;
    if (!LLSOUND_GetSoundPointer__FUiUiR18SOUND_ASSET_HANDLE(bank, id, &handle)) {
        *out = G_nullSoundAssetHandle;
    } else {
        *out = handle;
    }
    return out;
}
