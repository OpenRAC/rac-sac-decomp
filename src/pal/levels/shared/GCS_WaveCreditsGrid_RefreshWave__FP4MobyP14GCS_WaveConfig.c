/* GCS_WaveCreditsGrid_RefreshWave__FP4MobyP14GCS_WaveConfig -- 1504 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Restores the default settings of a credits letter wave, applies the values
 * set on the grid object over them and refreshes the letter emitter.
 *
 * The original also fetches the setting at 0x24 into a local flag that it never
 * reads; that call is kept as the retail code performs it.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct WaveFormation {
    int columns;                    /* 0x00 */
    int next_wave;                  /* 0x04 */
} WaveFormation;

typedef struct WaveWeaponTuning {
    int field_00;
    float field_04;                 /* 0x04 */
    float field_08;                 /* 0x08 */
    float field_0C;                 /* 0x0C */
    VEC3 field_10;                  /* 0x10 */
} WaveWeaponTuning;

typedef struct GCSENEMY_Emitter {
    WaveWeaponTuning *tuning;
    int values[2];
} GCSENEMY_Emitter;

typedef struct GCSLETTER_Config {
    int field_00;                   /* 0x00 */
    float field_04;                 /* 0x04 */
    int field_08;                   /* 0x08 */
    float speed;                    /* 0x0C */
    float acceleration;             /* 0x10 */
    int field_14;
    float field_18;                 /* 0x18 */
    float field_1C;                 /* 0x1C */
    int field_20;
    float field_24;                 /* 0x24 */
    float field_28;                 /* 0x28 */
    char pad_2C[0x10];
    float field_3C;                 /* 0x3C */
    float field_40;                 /* 0x40 */
} GCSLETTER_Config;

typedef struct GCS_WaveConfig GCS_WaveConfig;

struct GCS_WaveConfig {
    int mode;
    WaveFormation *formation;       /* 0x04 */
    void (*start)(const GCS_WaveConfig *config, int cell);  /* 0x08 */
    int field_0C[2];
    VEC3 field_14;                  /* 0x14 */
    int field_20;
    float field_24;                 /* 0x24 */
    GCSENEMY_Emitter *emitter;      /* 0x28 */
    GCSLETTER_Config *letter;       /* 0x2C */
    int field_30;
    VEC3 field_34;                  /* 0x34 */
    int field_40[5];
    VEC3 field_54;                  /* 0x54 */
    float field_60;                 /* 0x60 */
    float field_64;                 /* 0x64 */
    int field_68[2];
    float field_70;                 /* 0x70 */
    float field_74;                 /* 0x74 */
    float field_78;                 /* 0x78 */
    VEC3 field_7C;                  /* 0x7C */
    int field_88[2];
    float field_90;                 /* 0x90 */
    unsigned int flags;             /* 0x94 */
    int seed;                       /* 0x98 */
};

typedef struct Moby Moby;

typedef struct WaveCreditsGridParams {
    int field_00;
    Moby *next_grid;                /* 0x04 */
    unsigned char alternate;        /* 0x08 */
    char pad_09[3];
    float field_0C;                 /* 0x0C */
    int field_10;                   /* 0x10 */
    float field_14;                 /* 0x14 */
    float field_18;                 /* 0x18 */
    float field_1C;                 /* 0x1C */
    float field_20;                 /* 0x20 */
    unsigned char field_24;         /* 0x24 */
    char pad_25[3];
    VEC3 field_28;                  /* 0x28 */
    VEC3 field_34;                  /* 0x34 */
    int columns;                    /* 0x40 */
    float field_44;                 /* 0x44 */
    float field_48;                 /* 0x48 */
    float field_4C;                 /* 0x4C */
    VEC3 field_50;                  /* 0x50 */
    VEC3 field_5C;                  /* 0x5C */
    float field_68;                 /* 0x68 */
    float field_6C;                 /* 0x6C */
    float field_70;                 /* 0x70 */
    float speed;                    /* 0x74 */
    float acceleration;             /* 0x78 */
    float field_7C;                 /* 0x7C */
    float field_80;                 /* 0x80 */
    float field_84;                 /* 0x84 */
    float field_88;                 /* 0x88 */
    float field_8C;                 /* 0x8C */
    float field_90;                 /* 0x90 */
} WaveCreditsGridParams;

struct Moby {
    char pad_00[0x54];
    WaveCreditsGridParams *params;  /* 0x54 */
};

extern GCS_WaveConfig D_L24_00259AE0;
extern GCS_WaveConfig D_L24_00259A44;

extern void GCS_WaveCreditsGrid_Overridevalue__FPbPUc(unsigned char *value, unsigned char *setting);
extern void GCS_WaveCreditsGrid_Overridevalue__FP4VEC3T0f(VEC3 *value, VEC3 *setting, float scale);
extern void GCS_WaveCreditsGrid_Overridevalue__FPfT0f(float *value, float *setting, float scale);
extern void GCS_WaveCreditsGrid_Overridevalue__FPiT0(int *value, int *setting);
extern int GCS_GetWaveIndex__FP4Moby(Moby *grid);
extern void GCS_StartWaveLetter__FPC14GCS_WaveConfigi(const GCS_WaveConfig *config, int cell);
extern void GCSLETTER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSLETTER_Config(GCSENEMY_Emitter *emitter, GCSLETTER_Config *letter);

#define PER_SECOND 25.0f
#define PER_FRAME (1.0f / 25.0f)
#define PER_FRAME_SQUARED (PER_FRAME * PER_FRAME)
#define DEGREES 0.0174532924f

void GCS_WaveCreditsGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(Moby *grid, GCS_WaveConfig *config)
{
    WaveCreditsGridParams *params;
    GCS_WaveConfig *defaults;
    WaveFormation *formation;
    GCSENEMY_Emitter *emitter;
    WaveWeaponTuning *tuning;
    GCSLETTER_Config *letter;
    unsigned char enabled;
    int next_wave;

    params = grid->params;
    if (params->alternate) {
        defaults = &D_L24_00259AE0;
    } else {
        defaults = &D_L24_00259A44;
    }
    *config = *defaults;

    formation = config->formation;
    emitter = config->emitter;
    letter = config->letter;
    tuning = emitter->tuning;

    enabled = 0;
    GCS_WaveCreditsGrid_Overridevalue__FPbPUc(&enabled, &params->field_24);
    letter->field_00 = 0;

    GCS_WaveCreditsGrid_Overridevalue__FP4VEC3T0f(&config->field_14, &params->field_28, 1.0f);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&config->field_24, &params->field_14, PER_SECOND);
    GCS_WaveCreditsGrid_Overridevalue__FP4VEC3T0f(&config->field_34, &params->field_34, -1.0f);
    GCS_WaveCreditsGrid_Overridevalue__FP4VEC3T0f(&config->field_54, &params->field_34, 1.0f);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&config->field_60, &params->field_20, PER_SECOND);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&config->field_64, &params->field_18, PER_SECOND);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&config->field_70, &params->field_44, DEGREES);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&config->field_74, &params->field_48, DEGREES);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&config->field_78, &params->field_4C, DEGREES);
    GCS_WaveCreditsGrid_Overridevalue__FP4VEC3T0f(&config->field_7C, &params->field_50, 1.0f);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&config->field_90, &params->field_1C, PER_SECOND);

    GCS_WaveCreditsGrid_Overridevalue__FPiT0(&formation->columns, &params->columns);

    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&tuning->field_04, &params->field_68, DEGREES);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&tuning->field_08, &params->field_6C, DEGREES);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&tuning->field_0C, &params->field_70, DEGREES);
    GCS_WaveCreditsGrid_Overridevalue__FP4VEC3T0f(&tuning->field_10, &params->field_5C, 1.0f);

    GCS_WaveCreditsGrid_Overridevalue__FPiT0(&letter->field_08, &params->field_10);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&letter->field_04, &params->field_0C, 1.0f);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&letter->speed, &params->speed, PER_FRAME);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&letter->acceleration, &params->acceleration, PER_FRAME_SQUARED);
    if (letter->acceleration < letter->speed * PER_FRAME) {
        letter->acceleration = letter->speed * PER_FRAME;
    }
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&letter->field_18, &params->field_7C, PER_FRAME);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&letter->field_1C, &params->field_80, PER_FRAME_SQUARED);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&letter->field_24, &params->field_84, DEGREES);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&letter->field_28, &params->field_88, DEGREES);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&letter->field_3C, &params->field_8C, PER_SECOND);
    GCS_WaveCreditsGrid_Overridevalue__FPfT0f(&letter->field_40, &params->field_90, PER_SECOND);

    next_wave = GCS_GetWaveIndex__FP4Moby(params->next_grid);
    formation->next_wave = next_wave;
    if (next_wave == -1) {
        config->start = GCS_StartWaveLetter__FPC14GCS_WaveConfigi;
    }
    GCSLETTER_RefreshEmitter__FP16GCSENEMY_EmitterP16GCSLETTER_Config(emitter, letter);
}
