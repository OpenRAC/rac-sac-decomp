/* SecurityLaserController_Term__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts a security laser controller down: its lasers go dark and the enemy wave
 * tied to it, when there is one ready, starts.
 */

typedef struct Moby {
    char pad_00[0x30];
    float pos[4];                   /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    void *trigger;                  /* 0x00 */
} TriggerLink;

typedef struct SecurityLaserControllerParams {
    TriggerLink areas[3];           /* 0x00 */
    MobyLink wave;                  /* 0x0C */
    MobyLink generator;             /* 0x10 */
    MobyLink lasers[11];            /* 0x14 */
    float damage;                   /* 0x40 */
    MobyLink guard;                 /* 0x44 */
} SecurityLaserControllerParams;

extern void SecurityLaserController_SetEffectState__FP4Mobyb(Moby *self, int on);
extern void EnemyWave_Start__FP4Mobyb(Moby *wave, int immediate);

void SecurityLaserController_Term__FP4Moby(Moby *self)
{
    SecurityLaserControllerParams *params = self->params;
    Moby *wave;

    SecurityLaserController_SetEffectState__FP4Mobyb(self, 0);
    wave = params->wave.moby;
    if (wave != 0 && (wave->flags & 7) == 1)
        EnemyWave_Start__FP4Mobyb(wave, 0);
}
