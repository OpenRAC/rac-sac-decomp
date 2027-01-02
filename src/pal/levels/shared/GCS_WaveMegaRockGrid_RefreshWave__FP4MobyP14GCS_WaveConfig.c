/* GCS_WaveMegaRockGrid_RefreshWave__FP4MobyP14GCS_WaveConfig -- 1232 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Applies the values set on the grid's moby to a giant asteroid wave, converted from
 * seconds and degrees to frames and radians. In replay mode the grid is half as large
 * again and its launch interval shorter.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct GridParams {
    int unk_00;
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    float unk_10;                   /* 0x10 */
    float unk_14;                   /* 0x14 */
    float unk_18;                   /* 0x18 */
    float unk_1C;                   /* 0x1C */
    VEC3 unk_20;                    /* 0x20 */
    VEC3 unk_2C;                    /* 0x2C */
    int columns;                    /* 0x38 */
    int rows;                       /* 0x3C */
    float unk_40;                   /* 0x40 */
    float unk_44;                   /* 0x44 */
    float unk_48;                   /* 0x48 */
    VEC3 unk_4C;                    /* 0x4C */
    int unk_58;                     /* 0x58 */
    float unk_5C;                   /* 0x5C */
    float unk_60;                   /* 0x60 */
    int unk_64;                     /* 0x64 */
    float unk_68;                   /* 0x68 */
    int unk_6C;
    int unk_70;                     /* 0x70 */
    float unk_74;                   /* 0x74 */
    int unk_78;
    int unk_7C;                     /* 0x7C */
    float unk_80;                   /* 0x80 */
    int unk_84;
    VEC3 unk_88;                    /* 0x88 */
    float unk_94;                   /* 0x94 */
    float unk_98;                   /* 0x98 */
    float unk_9C;                   /* 0x9C */
    float unk_A0;                   /* 0xA0 */
    float unk_A4;                   /* 0xA4 */
    unsigned char fleeToPoint;      /* 0xA8 */
    char pad_A9[3];
    float fleeSpeed;                /* 0xAC */
    float fleeAcceleration;         /* 0xB0 */
    float unk_B4;                   /* 0xB4 */
    float unk_B8;                   /* 0xB8 */
    VEC3 fleePoint;                 /* 0xBC */
    float unk_C8;                   /* 0xC8 */
    VEC3 patrolA[4];                /* 0xCC */
    VEC3 patrolB[4];                /* 0xFC */
    float patrolTime[4];            /* 0x12C */
    unsigned char unk_13C;          /* 0x13C */
} GridParams;

typedef struct Moby {
    char pad_00[0x54];
    GridParams *params;             /* 0x54 */
} Moby;

typedef struct WaveFormation {
    int columns;
    int rows;
} WaveFormation;

typedef struct WaveWeaponTuning {
    int unk_00;
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    VEC3 unk_10;                    /* 0x10 */
} WaveWeaponTuning;

typedef struct GCSENEMY_Emitter {
    WaveWeaponTuning *tuning;
} GCSENEMY_Emitter;

typedef struct PatrolPoint {
    VEC3 unk_00;
    VEC3 unk_0C;
    float time;                     /* 0x18 */
} PatrolPoint;

typedef struct Volley {
    int count;
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
} Volley;

typedef struct GCSMEGAROCK_Config {
    int unk_00;
    float unk_04;                   /* 0x04 */
    float unk_08;                   /* 0x08 */
    float unk_0C;                   /* 0x0C */
    int fleeMode;                   /* 0x10 */
    float unk_14;                   /* 0x14 */
    float unk_18;                   /* 0x18 */
    float offscreenSpeed;           /* 0x1C */
    float offscreenAcceleration;    /* 0x20 */
    float unk_24;                   /* 0x24 */
    float unk_28;                   /* 0x28 */
    char pad_2C[0x10];
    float pointSpeed;               /* 0x3C */
    float pointAcceleration;        /* 0x40 */
    int unk_44;
    VEC3 point;                     /* 0x48 */
    int unk_54;
    PatrolPoint patrol[4];          /* 0x58 */
    unsigned char unk_C8;           /* 0xC8 */
    char pad_C9[3];
    float unk_CC;                   /* 0xCC */
    char pad_D0[0x18];
    Volley volleyA;                 /* 0xE8 */
    Volley volleyB;                 /* 0xF4 */
    int unk_100;                    /* 0x100 */
    float unk_104;                  /* 0x104 */
    float unk_108;                  /* 0x108 */
    Volley volleyC;                 /* 0x10C */
} GCSMEGAROCK_Config;

typedef struct GCS_WaveConfig {
    int type;
    WaveFormation *formation;       /* 0x04 */
    char pad_08[0xC];
    VEC3 unk_14;                    /* 0x14 */
    int unk_20;
    float unk_24;                   /* 0x24 */
    GCSENEMY_Emitter *emitter;      /* 0x28 */
    GCSMEGAROCK_Config *behaviour;  /* 0x2C */
    int unk_30;
    VEC3 unk_34;                    /* 0x34 */
    char pad_40[0x14];
    VEC3 unk_54;                    /* 0x54 */
    float unk_60;                   /* 0x60 */
    float unk_64;                   /* 0x64 */
    char pad_68[8];
    float unk_70;                   /* 0x70 */
    float unk_74;                   /* 0x74 */
    float unk_78;                   /* 0x78 */
    VEC3 unk_7C;                    /* 0x7C */
    char pad_88[8];
    float interval;                 /* 0x90 */
} GCS_WaveConfig;

#define FRAMES_PER_SECOND 25.0f
#define PER_FRAME (1.0f / 25.0f)
#define PER_FRAME_SQUARED (PER_FRAME * PER_FRAME)
#define DEG_TO_RAD (3.14159265f / 180.0f)

extern void GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(VEC3 *value, VEC3 *source, float scale);
extern void GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(float *value, float *source, float scale);
extern void GCS_WaveMegaRockGrid_OverrideValue__FPiT0(int *value, int *source);
extern void GCS_WaveMegaRockGrid_OverrideValue__FPbPUc(unsigned char *value, unsigned char *source);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void GCSMEGAROCK_RefreshEmitter__FP16GCSENEMY_EmitterP18GCSMEGAROCK_Config(GCSENEMY_Emitter *emitter,
    GCSMEGAROCK_Config *config);

void GCS_WaveMegaRockGrid_RefreshWave__FP4MobyP14GCS_WaveConfig(Moby *self, GCS_WaveConfig *config)
{
    GridParams *params = self->params;
    WaveFormation *formation = config->formation;
    GCSENEMY_Emitter *emitter = config->emitter;
    GCSMEGAROCK_Config *behaviour = config->behaviour;
    WaveWeaponTuning *tuning = emitter->tuning;
    unsigned char fleeToPoint;

    GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(&config->unk_14, &params->unk_20, 1.0f);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&config->unk_24, &params->unk_0C, FRAMES_PER_SECOND);
    GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(&config->unk_34, &params->unk_2C, -1.0f);
    GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(&config->unk_54, &params->unk_2C, 1.0f);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&config->unk_60, &params->unk_18, FRAMES_PER_SECOND);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&config->unk_64, &params->unk_10, FRAMES_PER_SECOND);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&config->unk_70, &params->unk_40, DEG_TO_RAD);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&config->unk_74, &params->unk_44, DEG_TO_RAD);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&config->unk_78, &params->unk_48, DEG_TO_RAD);
    GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(&config->unk_7C, &params->unk_4C, 1.0f);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&config->interval, &params->unk_14, FRAMES_PER_SECOND);
    GCS_WaveMegaRockGrid_OverrideValue__FPiT0(&formation->columns, &params->columns);
    GCS_WaveMegaRockGrid_OverrideValue__FPiT0(&formation->rows, &params->rows);

    if ((unsigned char)GLOBALVARS_IsInReplayMode__Fv()) {
        formation->columns = formation->columns * 3 / 2;
        formation->rows = formation->rows * 3 / 2;
        config->interval /= 1.5f;
    }

    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&tuning->unk_04, &params->unk_94, DEG_TO_RAD);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&tuning->unk_08, &params->unk_98, DEG_TO_RAD);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&tuning->unk_0C, &params->unk_9C, DEG_TO_RAD);
    GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(&tuning->unk_10, &params->unk_88, 1.0f);

    GCS_WaveMegaRockGrid_OverrideValue__FPiT0(&behaviour->unk_100, &params->unk_58);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->unk_108, &params->unk_5C, FRAMES_PER_SECOND);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->unk_104, &params->unk_60, FRAMES_PER_SECOND);
    GCS_WaveMegaRockGrid_OverrideValue__FPiT0(&behaviour->volleyC.count, &params->unk_64);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->volleyC.unk_08, &params->unk_68, FRAMES_PER_SECOND);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->volleyC.unk_04, &params->unk_68, FRAMES_PER_SECOND);
    GCS_WaveMegaRockGrid_OverrideValue__FPiT0(&behaviour->volleyB.count, &params->unk_70);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->volleyB.unk_08, &params->unk_74, FRAMES_PER_SECOND);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->volleyB.unk_04, &params->unk_74, FRAMES_PER_SECOND);
    GCS_WaveMegaRockGrid_OverrideValue__FPiT0(&behaviour->volleyA.count, &params->unk_7C);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->volleyA.unk_08, &params->unk_80, FRAMES_PER_SECOND);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->volleyA.unk_04, &params->unk_80, FRAMES_PER_SECOND);

    GCS_WaveMegaRockGrid_OverrideValue__FPbPUc(&behaviour->unk_C8, &params->unk_13C);
    GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(&behaviour->patrol[0].unk_00, &params->patrolA[0], 1.0f);
    GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(&behaviour->patrol[0].unk_0C, &params->patrolB[0], 1.0f);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->patrol[0].time, &params->patrolTime[0], FRAMES_PER_SECOND);
    GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(&behaviour->patrol[1].unk_00, &params->patrolA[1], 1.0f);
    GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(&behaviour->patrol[1].unk_0C, &params->patrolB[1], 1.0f);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->patrol[1].time, &params->patrolTime[1], FRAMES_PER_SECOND);
    GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(&behaviour->patrol[2].unk_00, &params->patrolA[2], 1.0f);
    GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(&behaviour->patrol[2].unk_0C, &params->patrolB[2], 1.0f);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->patrol[2].time, &params->patrolTime[2], FRAMES_PER_SECOND);
    GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(&behaviour->patrol[3].unk_00, &params->patrolA[3], 1.0f);
    GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(&behaviour->patrol[3].unk_0C, &params->patrolB[3], 1.0f);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->patrol[3].time, &params->patrolTime[3], FRAMES_PER_SECOND);

    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->unk_04, &params->unk_04, 1.0f);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->unk_08, &params->unk_08, 1.0f);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->unk_0C, &params->unk_1C, DEG_TO_RAD * PER_FRAME);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->unk_14, &params->unk_A0, PER_FRAME);
    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->unk_18, &params->unk_A4, PER_FRAME_SQUARED);

    GCS_WaveMegaRockGrid_OverrideValue__FPbPUc(&fleeToPoint, &params->fleeToPoint);
    if (fleeToPoint) {
        behaviour->fleeMode = 2;
        GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->pointSpeed, &params->fleeSpeed, PER_FRAME);
        GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->pointAcceleration,
            &params->fleeAcceleration, PER_FRAME_SQUARED);
        GCS_WaveMegaRockGrid_OverrideValue__FP4VEC3T0f(&behaviour->point, &params->fleePoint, 1.0f);
    } else {
        behaviour->fleeMode = 1;
        GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->offscreenSpeed, &params->fleeSpeed, PER_FRAME);
        GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->offscreenAcceleration,
            &params->fleeAcceleration, PER_FRAME_SQUARED);
        GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->unk_24, &params->unk_B4, DEG_TO_RAD);
        GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->unk_28, &params->unk_B8, DEG_TO_RAD);
    }

    GCS_WaveMegaRockGrid_OverrideValue__FPfT0f(&behaviour->unk_CC, &params->unk_C8, FRAMES_PER_SECOND);
    GCSMEGAROCK_RefreshEmitter__FP16GCSENEMY_EmitterP18GCSMEGAROCK_Config(emitter, behaviour);
}
