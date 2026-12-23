/* OperaSeaGod_Init__FP4Moby -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the sea god to its eyes and its other moby, places the
 * eyes and adds it to its enemy wave, or spawns it at once without a wave.
 */

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MobyLink {
    struct Moby *moby;                      /* 0x00 */
} MobyLink;

typedef struct SeaGodParams {
    MobyLink wave;                          /* 0x00 */
    MobyLink unk_04;                        /* 0x04 */
    char pad_08[8];
    MobyLink eyes[8];                       /* 0x10 */
} SeaGodParams;

typedef struct SeaGodState {
    char pad_00[0x20];
    int unk_20;                             /* 0x20 */
    int sound;                              /* 0x24 */
    unsigned char unk_28;                   /* 0x28 */
} SeaGodState;

typedef struct WaveState {
    char pad_00[0x68];
    unsigned char numEnemies;               /* 0x68 */
} WaveState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x14];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;               /* 0x74 */
} Moby;

typedef struct SoundInstance {
    int id;                                 /* 0x00 */
} SoundInstance;

extern SoundInstance G_invalidSoundHandle;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void OperaSeaGod_SetEyePos__FP4Moby(Moby *self);
extern void OperaSeaGod_SpawnInWave__FP4Moby(Moby *self);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*spawn)(Moby *enemy));

/* Adds an enemy to a wave that has room for it; without a wave it spawns now. */
static __inline__ void AddToWave(MobyLink *wave, Moby *enemy, void (*spawn)(Moby *enemy))
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(wave, 0)) {
        if (((WaveState *)wave->moby->state)->numEnemies < 12U) {
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(wave->moby, enemy, spawn);
        }
    } else if (spawn != 0) {
        spawn(enemy);
    }
}

int OperaSeaGod_Init__FP4Moby(Moby *self)
{
    SeaGodParams *params = self->params;
    SeaGodState *state = self->state;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->eyes[i], 0)) {
            return 0;
        }
    }
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_04, 0)) {
        return 0;
    }
    self->pos.y = -9.5f;
    OperaSeaGod_SetEyePos__FP4Moby(self);
    AddToWave(&params->wave, self, OperaSeaGod_SpawnInWave__FP4Moby);
    state->unk_20 = 0;
    state->sound = G_invalidSoundHandle.id;
    state->unk_28 = 0;
    self->drawFlags = 2;
    return 1;
}
