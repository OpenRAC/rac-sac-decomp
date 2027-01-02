/* ArenaFailureTrigger_Update__FP4Mobyf -- 696 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Watches the rules of the current arena challenge (damage taken, time limit,
 * custom conditions, kill counts) and fails or wins the challenge accordingly.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x274];
    float health;                   /* 0x274 */
} PLAYER;

typedef struct FailureParams {
    unsigned char limitDamage;      /* 0x00 */
    unsigned char ignoreHealing;    /* 0x01 */
    unsigned char useCondition[5];  /* 0x02 */
    char pad_07[9];
    unsigned char winOnTimeout;     /* 0x10 */
    char pad_11[3];
    float timeLimit;                /* 0x14 */
    float maxDamage;                /* 0x18 */
    unsigned int killsToWin;        /* 0x1C */
    unsigned int roundKillsToWin;   /* 0x20 */
} FailureParams;

typedef struct FailureState {
    Moby *challenge;                /* 0x00 */
    int (*condition[5])(Moby *);    /* 0x04 */
    float damage;                   /* 0x18 */
    float lastHealth;               /* 0x1C */
} FailureState;

enum { TRIGGER_IDLE, TRIGGER_WATCH, TRIGGER_FAIL, TRIGGER_WIN };

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern void HUDTIMER_Refresh__FUifUc(unsigned int text, float seconds, unsigned char frames);
extern void HUDKILLCOUNTER_Refresh__FUiUiUiUc(unsigned int text, unsigned int count,
                                              unsigned int goal, unsigned char frames);
extern unsigned int Arena_GetEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv(void);
extern unsigned int
Arena_GetAmountOfBaconedUpSausageAndButteredUpBaconRatchetHasFattenedHisAssWithThisRound__Fv(void);
extern void Arena_FailChallenge__FP4Moby(Moby *challenge);
extern void Arena_WinChallenge__FP4Moby(Moby *challenge);

void ArenaFailureTrigger_Update__FP4Mobyf(Moby *self, float dt)
{
    FailureState *state = self->state;
    FailureParams *params = self->params;
    float health;
    float lost;
    int i;

    switch (self->mode) {
    case TRIGGER_IDLE:
        break;

    case TRIGGER_WATCH:
        self->timer -= 1.0f;
        health = g_pActivePlayer.player->health;
        lost = state->lastHealth - health;
        if ((lost < 0.0f && !params->ignoreHealing) || lost > 0.0f)
            state->damage += lost;
        state->lastHealth = health;

        if (params->limitDamage) {
            if (state->damage >= params->maxDamage)
                self->mode = TRIGGER_FAIL;
        }

        if (params->timeLimit != 0.0f) {
            if (params->winOnTimeout) {
                HUDTIMER_Refresh__FUifUc(0x434, self->timer * (1.0f / 25.0f), 100);
                if (self->timer <= 0.0f)
                    self->mode = TRIGGER_WIN;
            } else {
                HUDTIMER_Refresh__FUifUc(0x435, self->timer * (1.0f / 25.0f), 100);
                if (self->timer <= 0.0f)
                    self->mode = TRIGGER_FAIL;
            }
        }

        for (i = 0; i < 5; i++) {
            if (params->useCondition[i] && state->condition[i] != 0) {
                if (state->condition[i](state->challenge))
                    self->mode = TRIGGER_FAIL;
            }
        }

        if (params->killsToWin != 0) {
            HUDKILLCOUNTER_Refresh__FUiUiUiUc(
                0x437, Arena_GetEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv(),
                params->killsToWin, 100);
            if (Arena_GetEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv() >= params->killsToWin)
                self->mode = TRIGGER_WIN;
        }

        if (params->roundKillsToWin != 0) {
            HUDKILLCOUNTER_Refresh__FUiUiUiUc(
                0x439,
                Arena_GetAmountOfBaconedUpSausageAndButteredUpBaconRatchetHasFattenedHisAssWithThisRound__Fv(),
                params->roundKillsToWin, 100);
            if (Arena_GetAmountOfBaconedUpSausageAndButteredUpBaconRatchetHasFattenedHisAssWithThisRound__Fv()
                >= params->roundKillsToWin)
                self->mode = TRIGGER_WIN;
        }
        break;

    case TRIGGER_FAIL:
        Arena_FailChallenge__FP4Moby(state->challenge);
        self->mode = TRIGGER_IDLE;
        break;

    case TRIGGER_WIN:
        Arena_WinChallenge__FP4Moby(state->challenge);
        self->mode = TRIGGER_IDLE;
        break;
    }
}
