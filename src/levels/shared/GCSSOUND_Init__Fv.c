/* GCSSOUND_Init__Fv -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the sound of every source and derives the values the sound code
 * uses at run time from the source's configuration.
 */

typedef struct {
    unsigned int soundId;   /* 0x00 */
    float field_04;         /* 0x04 */
    float field_08;         /* 0x08 */
    float field_0C;         /* 0x0C */
    float field_10;         /* 0x10 */
    char pad_14[8];
    float fadeIn;           /* 0x1C, largest volume rise per update */
    float fadeOut;          /* 0x20, largest volume fall per update */
    char pad_24[4];
    float loopVolume;       /* 0x28 */
} GCSSOUND_SourceConfig;    /* 0x2C */

extern GCSSOUND_SourceConfig g_gcssound_sourceConfig[];

typedef struct {
    unsigned int words[2];
} SOUND_ASSET_HANDLE;

typedef struct {
    SOUND_ASSET_HANDLE asset;   /* 0x00 */
    char pad_08[4];
    float rangeSquared;         /* 0x0C */
    int field_10;               /* 0x10 */
} GCSSOUND_Source;              /* 0x14 */

typedef struct {
    GCSSOUND_Source sources[42];    /* 0x000 */
} GCSSOUND_Globals;

extern GCSSOUND_Globals g_gcssound;
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void GCSSOUND_Init__Fv(void)
{
    int i;

    for (i = 0; i < 42; i++) {
        GCSSOUND_SourceConfig *config = &g_gcssound_sourceConfig[i];
        GCSSOUND_Source *source = &g_gcssound.sources[i];

        LoadSound(&source->asset, 0x6DBE0EA3, config->soundId);
        source->field_10 = 0;
        source->rangeSquared = config->field_10 * config->field_10;
        config->loopVolume = config->field_04 * 0.75f;
    }
}
