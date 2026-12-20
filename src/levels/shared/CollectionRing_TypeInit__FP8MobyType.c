/* CollectionRing_TypeInit__FP8MobyType -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the type's field at 0x3C in a module global, registers the attention
 * getter flare config, and looks up the collection ring sound assets.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PiggyNormal_TypeInit__FP8MobyType.c.
 */

struct SOUND_ASSET_HANDLE;

struct MobyType {
    char pad_00[0x3C];
    int field_3C;   /* 0x3C */
};

extern int D_L08_001EFF7C;
extern void AttentionGetter_FlareRegister__FP27AttentionGetter_FlareConfig(void *config);
extern unsigned char g_AttentionGetter_flareConfig[];
extern char D_L08_00321978[];
extern const unsigned int D_L08_00224388[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void CollectionRing_TypeInit__FP8MobyType(struct MobyType *type)
{
    unsigned char *cfg = g_AttentionGetter_flareConfig;

    D_L08_001EFF7C = type->field_3C;
    AttentionGetter_FlareRegister__FP27AttentionGetter_FlareConfig(cfg + 0x140);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)D_L08_00321978,
        0x6DBE0EA3, D_L08_00224388, 1);
}
