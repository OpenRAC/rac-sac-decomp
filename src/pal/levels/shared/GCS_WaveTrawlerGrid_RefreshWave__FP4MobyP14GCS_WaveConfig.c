/* GCS_WaveTrawlerGrid_RefreshWave__FP4MobyP14GCS_WaveConfig -- 936 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Exchanges the settings of a trawler wave with the tuning values of its grid
 * object, enlarges the formation in replay mode and refreshes the emitter.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_139720.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0x4];
    float field_04; /* 0x04 */
    float field_08; /* 0x08 */
    float field_0C; /* 0x0C */
    float field_10; /* 0x10 */
    float field_14; /* 0x14 */
    float field_18; /* 0x18 */
    VEC3 field_1C; /* 0x1C */
    VEC3 field_28; /* 0x28 */
    int field_34; /* 0x34 */
    int field_38; /* 0x38 */
    float field_3C; /* 0x3C */
    float field_40; /* 0x40 */
    float field_44; /* 0x44 */
    VEC3 field_48; /* 0x48 */
    int field_54; /* 0x54 */
    float field_58; /* 0x58 */
    float field_5C; /* 0x5C */
    int field_60; /* 0x60 */
    float field_64; /* 0x64 */
    float field_68; /* 0x68 */
    float field_6C; /* 0x6C */
    VEC3 field_70; /* 0x70 */
    float field_7C; /* 0x7C */
    float field_80; /* 0x80 */
    float field_84; /* 0x84 */
    float field_88; /* 0x88 */
    float field_8C; /* 0x8C */
    unsigned char ranged; /* 0x90 */
    char pad_91[3];
    float field_94; /* 0x94 */
    float field_98; /* 0x98 */
    float field_9C; /* 0x9C */
    float field_A0; /* 0xA0 */
    VEC3 field_A4; /* 0xA4 */
    float field_B0; /* 0xB0 */
} TrawlerTuning;

typedef struct {
    char pad_00[0x54];
    TrawlerTuning *tuning; /* 0x54 */
} Moby;

typedef struct {
    int field_00; /* 0x00 */
    int field_04; /* 0x04 */
} WaveFormation;

typedef struct {
    char pad_00[0x4];
    float field_04; /* 0x04 */
    float field_08; /* 0x08 */
    float field_0C; /* 0x0C */
    VEC3 field_10; /* 0x10 */
} EmitterRotation;

typedef struct {
    EmitterRotation *rotation; /* 0x00 */
} WaveEmitter;

typedef struct {
    char pad_00[0x4];
    float field_04; /* 0x04 */
    float field_08; /* 0x08 */
    int kind; /* 0x0C */
    float field_10; /* 0x10 */
    float field_14; /* 0x14 */
    float field_18; /* 0x18 */
    float field_1C; /* 0x1C */
    float field_20; /* 0x20 */
    float field_24; /* 0x24 */
    char pad_28[0x10];
    float field_38; /* 0x38 */
    float field_3C; /* 0x3C */
    char pad_40[0x4];
    VEC3 field_44; /* 0x44 */
    char pad_50[0x4];
    float field_54; /* 0x54 */
    char pad_58[0x4];
    int field_5C; /* 0x5C */
    float field_60; /* 0x60 */
    float field_64; /* 0x64 */
    int field_68; /* 0x68 */
    float field_6C; /* 0x6C */
    float field_70; /* 0x70 */
    int field_74; /* 0x74 */
    float field_78; /* 0x78 */
    float field_7C; /* 0x7C */
} WaveBehaviour;

typedef struct {
    char pad_00[0x4];
    WaveFormation *formation; /* 0x04 */
    char pad_08[0xC];
    VEC3 field_14; /* 0x14 */
    char pad_20[0x4];
    float field_24; /* 0x24 */
    WaveEmitter *emitter; /* 0x28 */
    WaveBehaviour *behaviour; /* 0x2C */
    char pad_30[0x4];
    VEC3 field_34; /* 0x34 */
    char pad_40[0x14];
    VEC3 field_54; /* 0x54 */
    float field_60; /* 0x60 */
    float field_64; /* 0x64 */
    char pad_68[0x8];
    float field_70; /* 0x70 */
    float field_74; /* 0x74 */
    float field_78; /* 0x78 */
    VEC3 field_7C; /* 0x7C */
    char pad_88[0x8];
    float field_90; /* 0x90 */
} GCS_WaveConfig;

extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void GCS_WaveTrawlerGrid_OverrideValue__FP4VEC3T0f(VEC3 *value, VEC3 *tuned, float scale);
extern void GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(float *value, float *tuned, float scale);
extern void GCS_WaveTrawlerGrid_OverrideValue__FPiT0(int *value, int *tuned);
extern void GCS_WaveTrawlerGrid_OverrideValue__FPbPUc(unsigned char *value, unsigned char *tuned);
extern void GCSTRAWLER_RefreshEmitter__FP16GCSENEMY_EmitterP17GCSTRAWLER_Config(WaveEmitter *emitter, WaveBehaviour *config);

void GCS_WaveTrawlerGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(Moby *moby, GCS_WaveConfig *config)
{
    unsigned char ranged;
    TrawlerTuning *tuning = moby->tuning;
    WaveEmitter *emitter = config->emitter;
    WaveFormation *formation = config->formation;
    WaveBehaviour *behaviour = config->behaviour;
    EmitterRotation *rotation = emitter->rotation;

    GCS_WaveTrawlerGrid_OverrideValue__FP4VEC3T0f(&config->field_14, &tuning->field_1C, 1.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&config->field_24, &tuning->field_0C, 25.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FP4VEC3T0f(&config->field_34, &tuning->field_28, -1.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FP4VEC3T0f(&config->field_54, &tuning->field_28, 1.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&config->field_60, &tuning->field_18, 25.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&config->field_64, &tuning->field_10, 25.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&config->field_70, &tuning->field_3C, 0.017453292f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&config->field_74, &tuning->field_40, 0.017453292f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&config->field_78, &tuning->field_44, 0.017453292f);
    GCS_WaveTrawlerGrid_OverrideValue__FP4VEC3T0f(&config->field_7C, &tuning->field_48, 1.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&config->field_90, &tuning->field_14, 25.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FPiT0(&formation->field_00, &tuning->field_34);
    GCS_WaveTrawlerGrid_OverrideValue__FPiT0(&formation->field_04, &tuning->field_38);
    if ((unsigned char)GLOBALVARS_IsInReplayMode__Fv()) {
        formation->field_00 = formation->field_00 * 3 / 2;
        formation->field_04 = formation->field_04 * 3 / 2;
        config->field_90 = config->field_90 / 1.5f;
    }
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&rotation->field_04, &tuning->field_7C, 0.017453292f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&rotation->field_08, &tuning->field_80, 0.017453292f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&rotation->field_0C, &tuning->field_84, 0.017453292f);
    GCS_WaveTrawlerGrid_OverrideValue__FP4VEC3T0f(&rotation->field_10, &tuning->field_70, 1.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FPiT0(&behaviour->field_5C, &tuning->field_54);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_64, &tuning->field_58, 25.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_60, &tuning->field_5C, 25.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FPiT0(&behaviour->field_68, &tuning->field_60);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_70, &tuning->field_64, 25.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_6C, &tuning->field_68, 25.0f);
    behaviour->field_74 = behaviour->field_68;
    behaviour->field_7C = behaviour->field_70;
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_78, &tuning->field_6C, 25.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_04, &tuning->field_04, 1.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_08, &tuning->field_08, 1.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_10, &tuning->field_88, 1.0f / 25.0f);
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_14, &tuning->field_8C, (1.0f / 25.0f) * (1.0f / 25.0f));
    GCS_WaveTrawlerGrid_OverrideValue__FPbPUc(&ranged, &tuning->ranged);
    if (ranged) {
        behaviour->kind = 2;
        GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_38, &tuning->field_94, 1.0f / 25.0f);
        GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_3C, &tuning->field_98, (1.0f / 25.0f) * (1.0f / 25.0f));
        GCS_WaveTrawlerGrid_OverrideValue__FP4VEC3T0f(&behaviour->field_44, &tuning->field_A4, 1.0f);
    } else {
        behaviour->kind = 1;
        GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_18, &tuning->field_94, 1.0f / 25.0f);
        GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_1C, &tuning->field_98, (1.0f / 25.0f) * (1.0f / 25.0f));
        GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_20, &tuning->field_9C, 0.017453292f);
        GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_24, &tuning->field_A0, 0.017453292f);
    }
    GCS_WaveTrawlerGrid_OverrideValue__FPfT0f(&behaviour->field_54, &tuning->field_B0, 25.0f);
    GCSTRAWLER_RefreshEmitter__FP16GCSENEMY_EmitterP17GCSTRAWLER_Config(emitter, behaviour);
}
