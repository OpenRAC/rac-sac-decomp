/* Level08EndDoorLockLogic_Update__FP4Mobyf -- 512 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Watches the first enemy wave: when few enough enemies are left it starts the
 * second wave, awards the skill point if nobody was ever alerted, and keeps
 * the new enemies alerted to the player until a timer runs out.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct WaveEnemy {
    int active;                 /* 0x00 */
    char pad_04[0x1C];
} WaveEnemy;

typedef struct Moby Moby;

typedef struct LockParams {
    Moby *wave;                 /* 0x00 */
    Moby *alert;                /* 0x04 */
    Moby *nextWave;             /* 0x08 */
} LockParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    LockParams *params;         /* 0x54 */
    WaveEnemy *state;           /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

typedef struct SkillPointTempData {
    char pad_00[0xD];
    unsigned char unseen;       /* 0x0D */
    char pad_0E[2];
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern PLAYER *g_pActivePlayer;
extern int Alert_CheckAlerted__FP4MobyP4VEC3(Moby *moby, VEC3 *point);
extern int Alert_IsPlayerEngaged__Fv(void);
extern void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *moby, const VEC3 *point);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void EnemyWave_Start__FP4Mobyb(Moby *moby, int restart);

static __inline__ unsigned int CountActive(Moby *wave)
{
    WaveEnemy *enemies = wave->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (enemies[i].active) {
            count++;
        }
    }
    return count;
}

static __inline__ void StartNextWave(Moby *self, LockParams *params)
{
    EnemyWave_Start__FP4Mobyb(params->nextWave, 0);
    self->phase = 1;
    self->timer = 10.0f;
    self->mode = 0;
}

void Level08EndDoorLockLogic_Update__FP4Mobyf(Moby *self, float dt)
{
    LockParams *params = self->params;

    if (g_skillPointTempData.unseen > 0 && g_skillPointTempData.unseen < 0x40
        && Alert_CheckAlerted__FP4MobyP4VEC3(params->alert, 0)) {
        g_skillPointTempData.unseen = 0x80;
    }
    if (self->phase == 0) {
        if (Alert_IsPlayerEngaged__Fv() && CountActive(params->wave) <= 3.0f) {
            StartNextWave(self, params);
        } else if (!Alert_IsPlayerEngaged__Fv() && CountActive(params->wave) == 0) {
            if (g_skillPointTempData.unseen > 0 && g_skillPointTempData.unseen < 0x40) {
                HUD_oneLiner__FPCcUi(0, 0x765);
                GLOBAL_SetFlagBit__FUiUcUc(0x1D, 0xFF, 6);
                g_skillPointTempData.unseen = 0x40;
            }
            StartNextWave(self, params);
        }
    } else if (self->phase == 1) {
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            self->phase = 2;
        } else {
            Alert_SetAlerted__FP4MobyPC4VEC3(params->alert, &g_pActivePlayer->pos);
        }
    }
}
