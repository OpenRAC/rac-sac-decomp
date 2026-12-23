/* RaceSharedSound_Init__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the eleven shared race sounds, using the list that belongs to the
 * current level.
 */

struct SOUND_ASSET_HANDLE {
    unsigned int word_00;       /* 0x00 */
    unsigned int word_04;       /* 0x04 */
};

extern int G_levelId;
extern struct SOUND_ASSET_HANDLE g_rssSoundHandle[];
extern const unsigned int D_L17_00231178[];
extern const unsigned int D_L17_002311A8[];

extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h, unsigned int id, const unsigned int *list, int count);

void RaceSharedSound_Init__Fv(void)
{
    if (G_levelId == 17) {
        LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(g_rssSoundHandle, 0x6DBE0EA3, D_L17_00231178, 11);
    } else {
        LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(g_rssSoundHandle, 0x6DBE0EA3, D_L17_002311A8, 11);
    }
}
