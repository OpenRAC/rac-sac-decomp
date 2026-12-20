/* Lvl04Gondola_InitType__FP8MobyType -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers and refreshes a table of effect configs, then looks up the
 * gondola sound assets for the moby type.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;
struct JET_EffectConfig;

extern char D_L10_003B2578[];
extern struct SOUND_ASSET_HANDLE D_L10_003B2A58;
extern const unsigned int D_L10_002AEEE0[];

extern void JET_EffectRegister__FP16JET_EffectConfig(struct JET_EffectConfig *cfg);
extern void JET_EffectRefreshConfig__FP16JET_EffectConfig(struct JET_EffectConfig *cfg);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void Lvl04Gondola_InitType__FP8MobyType(struct MobyType *self)
{
    char *p = D_L10_003B2578;
    char *end = p + 0x4E0;

    do {
        JET_EffectRegister__FP16JET_EffectConfig((struct JET_EffectConfig *)p);
        JET_EffectRefreshConfig__FP16JET_EffectConfig((struct JET_EffectConfig *)p);
        p += 0x1A0;
    } while (p < end);

    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L10_003B2A58, 0x6DBE0EA3,
        D_L10_002AEEE0, 4);
}
