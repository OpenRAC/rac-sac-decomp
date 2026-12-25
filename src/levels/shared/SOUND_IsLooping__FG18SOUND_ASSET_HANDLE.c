/* SOUND_IsLooping__FG18SOUND_ASSET_HANDLE -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the sound asset is flagged as looping. A null handle is not.
 * The function receives the address of the handle.
 */

typedef struct {
    unsigned int flags;             /* 0x00; bit 0 = looping */
    int unk_04;                     /* 0x04 */
} SoundDef;

typedef struct {
    char pad_00[0x0C];
    unsigned short def;             /* 0x0C */
    char pad_0E[2];
} SoundEntry;

typedef struct {
    char pad_00[0x20];
    SoundEntry *entries;            /* 0x20 */
    char pad_24[4];
    SoundDef *defs;                 /* 0x28 */
} SoundBank;

typedef struct {
    SoundBank *bank;                /* 0x00 */
    unsigned int index;             /* 0x04 */
} SOUND_ASSET_HANDLE;

int SOUND_IsLooping__FG18SOUND_ASSET_HANDLE(SOUND_ASSET_HANDLE *handle)
{
    SoundBank *bank = handle->bank;
    SoundEntry *entry;
    SoundDef *def;

    if (bank == 0) {
        return 0;
    }
    entry = &bank->entries[handle->index];
    def = &bank->defs[entry->def];
    return def->flags & 1;
}
