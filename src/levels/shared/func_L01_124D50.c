/* func_L01_124D50 -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the handles of the two sounds of the owner; a sound without an identifier
 * gets the null handle.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned char bytes[8];
} SOUND_ASSET_HANDLE;

/* One sound of the type: its identifiers and the handle found for them. */
typedef struct TypeSound {
    unsigned int bank;                  /* 0x00 */
    unsigned int id;                    /* 0x04 */
    SOUND_ASSET_HANDLE handle;          /* 0x08 */
} TypeSound;

typedef struct SoundOwner {
    char pad_00[0x3C];
    TypeSound sounds[2];                /* 0x3C */
} SoundOwner;

extern const SOUND_ASSET_HANDLE G_nullSoundAssetHandle;
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *found, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    if (id != 0) {
        LOADER_FindSound__FUiUi(&found, bank, id);
    } else {
        found = G_nullSoundAssetHandle;
    }
    *out = found;
}

void func_L01_124D50(SoundOwner *self)
{
    int i;

    for (i = 0; i != 2; i++) {
        LoadSound(&self->sounds[i].handle, self->sounds[i].bank, self->sounds[i].id);
    }
}
