/* Arena_PreCalcXPForChallenge__FP4Moby -- 1048 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out how much experience and how many bolts each enemy type of an arena
 * challenge is worth: counts the enemies of all waves, then shares the
 * challenge's reward between them by weight.
 */

typedef struct ArenaChallenge {
    char pad_00[0x28];
    int index;                  /* 0x28 */
} ArenaChallenge;

typedef struct ChallengeInfo {
    char pad_00[0x20];
    unsigned int xp[2];         /* 0x20, first play and replay */
    unsigned int bolts;         /* 0x28 */
    int unk_2C;
} ChallengeInfo;

typedef struct ArenaInfo {
    ChallengeInfo challenges[8];
} ArenaInfo;

typedef struct EnemyWeight {
    int unk_00;
    int unk_04;
    unsigned int weight;        /* 0x08 */
} EnemyWeight;

typedef struct WaveParams {
    int unk_00;
    struct Moby *next;          /* 0x04 */
} WaveParams;

typedef struct Moby {
    char pad_00[0x54];
    WaveParams *params;         /* 0x54 */
} Moby;

#define ENEMY_TYPES 19
#define MAX_WAVES 32

extern int G_levelId;
extern ArenaChallenge D_L01_002541B8;
extern ArenaInfo D_L01_002542A0[];
extern unsigned int D_L01_00254B2C;
extern unsigned int D_L01_00254B30[ENEMY_TYPES];
extern int D_L01_00254BE0[ENEMY_TYPES];
extern int D_L01_00254C90[ENEMY_TYPES];
extern int D_L01_00254D40[ENEMY_TYPES];
extern EnemyWeight D_L01_002944D8[ENEMY_TYPES];

extern unsigned int Arena_GetWinCount__FUiUi(unsigned int level, unsigned int challenge);
extern unsigned int Arena_GetRemapedLevelID__FUi(unsigned int arena);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void Arena_ReCalcXPForChallenge_PunishmentWave__FP4Moby(Moby *wave);

void Arena_PreCalcXPForChallenge__FP4Moby(Moby *moby)
{
    Moby *visited[MAX_WAVES];
    Moby *wave;
    unsigned int count;
    int done;
    float scale;
    unsigned int xp;
    unsigned int bolts;

    {
        unsigned int i;

        for (i = 0; i < ENEMY_TYPES; i++) {
            D_L01_00254B30[i] = 0;
            D_L01_00254BE0[i] = 0;
            D_L01_00254C90[i] = 0;
        }
    }
    D_L01_00254B2C = 1;

    scale = Arena_GetWinCount__FUiUi(G_levelId, D_L01_002541B8.index) != 0 ? 0.25f : 1.0f;

    xp = (unsigned int)(D_L01_002542A0[Arena_GetRemapedLevelID__FUi(G_levelId)].challenges[D_L01_002541B8.index].xp[GLOBALVARS_IsInReplayMode__Fv() ? 1u : 0u] * scale);
    bolts = (unsigned int)(D_L01_002542A0[Arena_GetRemapedLevelID__FUi(G_levelId)].challenges[D_L01_002541B8.index].bolts * scale);

    wave = moby;
    count = 0;
    done = 0;
    while (wave != 0 && !done) {
        unsigned int i;

        visited[count++] = wave;
        if (count >= MAX_WAVES)
            done = 1;
        Arena_ReCalcXPForChallenge_PunishmentWave__FP4Moby(wave);
        wave = wave->params->next;
        for (i = 0; i < count; i++) {
            if (wave == visited[i])
                done = 1;
        }
    }

    {
        unsigned int i;

        for (i = 0; i < ENEMY_TYPES; i++) {
            D_L01_00254C90[i] = (float)(D_L01_00254B30[i] * D_L01_002944D8[i].weight) / (float)D_L01_00254B2C * (float)xp;
            D_L01_00254D40[i] = (float)(D_L01_00254B30[i] * D_L01_002944D8[i].weight) / (float)D_L01_00254B2C * (float)bolts;
        }
    }
}
