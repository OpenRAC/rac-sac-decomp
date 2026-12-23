/* Arena2Cart_TypeInit__FP8MobyType -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the shrapnel groups of the two cart forms and finds the cart sounds.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct {
    char pad_00[0x34];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms; /* 0x04 */
} MobyType;

typedef struct {
    char pad_00[0x34];
} LWSHRAPNEL_Group;

typedef struct LWSHRAPNEL_Config LWSHRAPNEL_Config;

extern LWSHRAPNEL_Config D_L09_00292B00;
extern LWSHRAPNEL_Group D_L09_003DA6E0[2];
extern SOUND_ASSET_HANDLE D_L09_003D3758[3];
extern const unsigned int D_L09_002D2120[];

extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(LWSHRAPNEL_Config *config);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
    LWSHRAPNEL_Group *group, const MobyForm *form, const LWSHRAPNEL_Config *config);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(
    SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

void Arena2Cart_TypeInit__FP8MobyType(MobyType *type)
{
    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(&D_L09_00292B00);
    LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
        &D_L09_003DA6E0[0], &type->forms[0], &D_L09_00292B00);
    LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
        &D_L09_003DA6E0[1], &type->forms[1], &D_L09_00292B00);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L09_003D3758, 0x6DBE0EA3, D_L09_002D2120, 3);
}
