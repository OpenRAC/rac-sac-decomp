/* Level08Hatch_InitType__FP8MobyType -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the sound of the breaking hatch and registers its explosion effect.
 */

typedef struct MobyType MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L22_003C1F98;

extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void Level08Hatch_InitType__FP8MobyType(MobyType *self)
{
    LoadSound(&D_L22_003C1F98, 0x6DBE0EA3, 0x1831175D);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x15);
}
