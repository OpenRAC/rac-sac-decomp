/* PirateCannonShot_InitType__FP8MobyType -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the pirate cannon shot type, registers its firecracker actor and looks
 * up its sound.
 */

typedef struct MobyType MobyType;

typedef struct {
    unsigned char unk_00[8];
} SOUND_ASSET_HANDLE;

extern MobyType *D_L23_0020C754;
extern SOUND_ASSET_HANDLE D_L23_00340790;
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *dest, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE sound;

    LOADER_FindSound__FUiUi(&sound, bank, id);
    *dest = sound;
}

void PirateCannonShot_InitType__FP8MobyType(MobyType *type)
{
    D_L23_0020C754 = type;
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x2A);
    LoadSound(&D_L23_00340790, 0x6DBE0EA3, 0x3F625976);
}
