/* DamCow_InitType__FP8MobyType -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the dam cow type, registers its firecracker actor and looks
 * up its sound.
 */

typedef struct MobyType MobyType;

typedef struct {
    unsigned char unk_00[8];
} SOUND_ASSET_HANDLE;

extern MobyType *D_L27_0020B738;
extern SOUND_ASSET_HANDLE D_L27_00340F98;
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *dest, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE sound;

    LOADER_FindSound__FUiUi(&sound, bank, id);
    *dest = sound;
}

void DamCow_InitType__FP8MobyType(MobyType *type)
{
    D_L27_0020B738 = type;
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x2C);
    LoadSound(&D_L27_00340F98, 0x83D3A286, 0x38F2D933);
}
