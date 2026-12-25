/* ScrewChunk_TypeInit__FP8MobyType -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares one shrapnel group for each of the six forms of the chunk, then looks up
 * the breaking sound.
 */

typedef struct MobyForm {
    char pad_00[0x34];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x04];
    MobyForm *forms;            /* 0x04 */
} MobyType;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x34];
} LWSHRAPNEL_Group;

typedef struct SoundHandle SoundHandle;

extern LWSHRAPNEL_Group D_L03_003DD890[6];
extern char D_L03_002960B0[];
extern SoundHandle D_L03_003DAA88;
extern const unsigned int D_L03_002D8120[];
extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(void *config);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(LWSHRAPNEL_Group *group, const MobyForm *form, const void *config);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SoundHandle *handles, unsigned int bank, const unsigned int *ids, int count);

void ScrewChunk_TypeInit__FP8MobyType(MobyType *type)
{
    unsigned int i;

    for (i = 0; i < 6; i++) {
        LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(D_L03_002960B0);
        LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(&D_L03_003DD890[i], &type->forms[i], D_L03_002960B0);
    }
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L03_003DAA88, 0x6DBE0EA3, D_L03_002D8120, 1);
}
