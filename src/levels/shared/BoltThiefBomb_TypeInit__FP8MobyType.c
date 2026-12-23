/* BoltThiefBomb_TypeInit__FP8MobyType -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the explosion effect of the bolt thief bomb and looks up its
 * sound, which lives in another bank on levels 16 and 29.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern int G_levelId;
extern SOUND_ASSET_HANDLE D_L16_003B9100;
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void BoltThiefBomb_TypeInit__FP8MobyType(void *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(7);
    if (G_levelId == 16 || G_levelId == 29) {
        LoadSound(&D_L16_003B9100, 0x574B54EE, 0x3515F21D);
    } else {
        LoadSound(&D_L16_003B9100, 0x0CAD4AF1, 0x3BD64EFD);
    }
}
