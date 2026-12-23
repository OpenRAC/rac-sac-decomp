/* LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up one sound asset for each name of a list and stores the handles in
 * consecutive slots of the output array.
 */

struct SOUND_ASSET_HANDLE {
    unsigned char pad_00[8];     /* 8-byte opaque handle */
};

extern void LOADER_FindSound__FUiUi(struct SOUND_ASSET_HANDLE *found, unsigned int id, unsigned int name);

void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *out,
    unsigned int id, const unsigned int *names, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        struct SOUND_ASSET_HANDLE found;

        LOADER_FindSound__FUiUi(&found, id, names[i]);
        out[i] = found;
    }
}

