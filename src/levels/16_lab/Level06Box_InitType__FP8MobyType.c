/* Level06Box_InitType__FP8MobyType -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the boxes' jet effect and looks up the five sounds they play.
 */

struct MobyType;
struct JET_EffectConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char bytes[8];         /* 0x00 */
} SOUND_ASSET_HANDLE;

extern struct JET_EffectConfig D_L16_003BC868;
extern SOUND_ASSET_HANDLE D_L16_003BC840;
extern SOUND_ASSET_HANDLE D_L16_003BC848;
extern SOUND_ASSET_HANDLE D_L16_003BC850;
extern SOUND_ASSET_HANDLE D_L16_003BC858;
extern SOUND_ASSET_HANDLE D_L16_003BC860;

extern void JET_EffectRegister__FP16JET_EffectConfig(struct JET_EffectConfig *config);
extern void JET_EffectRefreshConfig__FP16JET_EffectConfig(struct JET_EffectConfig *config);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank,
                                                   unsigned int id);

static __inline__ void FindSound(SOUND_ASSET_HANDLE *sound, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *sound = found;
}

void Level06Box_InitType__FP8MobyType(struct MobyType *type)
{
    JET_EffectRegister__FP16JET_EffectConfig(&D_L16_003BC868);
    JET_EffectRefreshConfig__FP16JET_EffectConfig(&D_L16_003BC868);
    FindSound(&D_L16_003BC840, 0x6DBE0EA3, 0x697B9581);
    FindSound(&D_L16_003BC848, 0x6DBE0EA3, 0x8F2639DB);
    FindSound(&D_L16_003BC850, 0x6DBE0EA3, 0xD1DAE9D1);
    FindSound(&D_L16_003BC858, 0x6DBE0EA3, 0xFC25F1C9);
    FindSound(&D_L16_003BC860, 0x6DBE0EA3, 0xEDB979D5);
}
