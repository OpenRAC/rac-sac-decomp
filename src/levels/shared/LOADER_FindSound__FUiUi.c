/* LOADER_FindSound__FUiUi -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves a sound asset by bank and id into a local handle, starting from
 * the shared null handle, and copies the result to the caller's handle. The
 * lookup is skipped when either key is zero.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];     /* 0x00 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE G_nullSoundAssetHandle;
extern void LLSOUND_GetSoundPointer__FUiUiR18SOUND_ASSET_HANDLE(unsigned int bank, unsigned int id, SOUND_ASSET_HANDLE *handle);

SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE local = G_nullSoundAssetHandle;

    if (bank != 0 && id != 0) {
        LLSOUND_GetSoundPointer__FUiUiR18SOUND_ASSET_HANDLE(bank, id, &local);
    }
    *out = local;
    return out;
}
