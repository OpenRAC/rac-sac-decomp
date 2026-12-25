/* KudzuEye_InitType__FP8MobyType -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the sounds of the kudzu eye: one single sound and a list of four.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L23_003405D8;
extern SOUND_ASSET_HANDLE D_L23_003405B8[4];
extern const unsigned int D_L23_00243A70[4];

extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out, unsigned int bank, const unsigned int *ids, int count);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void KudzuEye_InitType__FP8MobyType(struct MobyType *type)
{
    LoadSound(&D_L23_003405D8, 0x6DBE0EA3, 0x28E6BBDC);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L23_003405B8, 0x611FBB6B, D_L23_00243A70, 4);
}
