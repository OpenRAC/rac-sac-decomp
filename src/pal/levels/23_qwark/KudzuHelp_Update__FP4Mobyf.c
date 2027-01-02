/* KudzuHelp_Update__FP4Mobyf -- 1324 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the help messages and voice lines of the kudzu fight, as the player enters
 * their triggers and the fight advances.
 * The results of the calls that show or forget a message are not used. The random
 * line is still compared with 2 when only that value is left.
 */

struct Trigger;

typedef struct EnemySlot {
    struct Moby *moby; /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

typedef struct EnemyWaveState {
    EnemySlot slots[12]; /* 0x000 */
} EnemyWaveState;

typedef struct Moby {
    char pad_00[0x54];
    void *params; /* 0x54 */
    void *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0x8];
    float timer; /* 0x70 */
} Moby;

typedef struct KudzuHelpParams {
    struct Trigger *noseConeTrigger; /* 0x00 */
    struct Trigger *cannonTrigger; /* 0x04 */
    struct Trigger *findCannonTrigger; /* 0x08 */
    struct Trigger *findCannonTrigger2; /* 0x0C */
    Moby *wave; /* 0x10 */
    Moby *cannon; /* 0x14 */
    struct Trigger *blasterTrigger; /* 0x18 */
    Moby *nuns; /* 0x1C */
    struct Trigger *nunTriggers[4]; /* 0x20 */
    struct Trigger *punchTrigger; /* 0x30 */
    struct Trigger *lessonTrigger; /* 0x34 */
    struct Trigger *lessonTrigger2; /* 0x38 */
} KudzuHelpParams;

typedef struct KudzuHelpState {
    float jumpTimer; /* 0x00 */
    int unk_04; /* 0x04 */
    unsigned char lemonInPlace; /* 0x08 */
    unsigned char lemonCount; /* 0x09 */
} KudzuHelpState;

extern unsigned char D_L23_0020C57C;
extern unsigned char D_L23_0020C57D;
extern const char D_L23_002423D8[];
extern const char D_L23_002423F0[];
extern const char D_L23_00242400[];
extern const char D_L23_00242418[];
extern const char D_L23_00242430[];
extern const char D_L23_00242448[];
extern const char D_L23_00242468[];
extern const char D_L23_00242480[];
extern const char D_L23_00242498[];
extern const char D_L23_002424B8[];
extern const char D_L23_002424D8[];
extern const char D_L23_002424E8[];

extern int rand(void);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int duration, int a3, int a4);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_WasShown__Fi(int id);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const struct Trigger *trigger);
extern int Lvl08Satellite_IsAlive__Fv(void);
extern int PirateCannon_IsPlayerUsable__FP4Moby(Moby *moby);

#define SHOW_HELP(text, id, prompt) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, prompt, 0); \
    } while (0)

static __inline__ int CountEnemies(const Moby *wave)
{
    const EnemyWaveState *state = wave->state;
    int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (state->slots[i].moby != 0) {
            count++;
        }
    }
    return count;
}

void KudzuHelp_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    KudzuHelpParams *params = self->params;
    KudzuHelpState *state = self->state;
    int i;

    if ((params->nuns->flags & 0x11) == 0x11) {
        SHOW_HELP(D_L23_002423D8, -0x10F, 0);
    }
    if (HUDHELP_WasShown__Fi(-0xA2)) {
        if (!HUDHELP_WasShown__Fi(-0xA6)) {
            state->jumpTimer += 1.0f / 25.0f;
            if (state->jumpTimer >= 15.0f) {
                SHOW_HELP(D_L23_002423F0, -0xA6, 1);
            }
        }
    } else if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->noseConeTrigger)) {
        SHOW_HELP(D_L23_00242400, -0xA2, 1);
    }
    if (Lvl08Satellite_IsAlive__Fv() && !HUDHELP_WasShown__Fi(-0xA3)
        && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->cannonTrigger)) {
        SHOW_HELP(D_L23_00242418, -0xA3, 1);
    }
    if (!D_L23_0020C57C && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->findCannonTrigger)
        && CountEnemies(params->wave) == 0) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x1DD);
        SHOW_HELP(D_L23_00242430, -0x1DD, 0);
        D_L23_0020C57C = 1;
    }
    if (!D_L23_0020C57D && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->findCannonTrigger2)
        && PirateCannon_IsPlayerUsable__FP4Moby(params->cannon)) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x1DD);
        SHOW_HELP(D_L23_00242430, -0x1DD, 1);
        D_L23_0020C57D = 1;
    }
    if (!HUDHELP_WasShown__Fi(-0xA5) && state->lemonInPlace) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 2.0f) {
            SHOW_HELP(D_L23_00242448, -0xA5, 1);
        }
    }
    if (!HUDHELP_WasShown__Fi(-0x111) && state->lemonCount >= 3) {
        SHOW_HELP(D_L23_00242468, -0x111, 0);
    }
    if (!HUDHELP_WasShown__Fi(-0xBA) && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->blasterTrigger)) {
        SHOW_HELP(D_L23_00242480, -0xBA, 1);
    }
    for (i = 0; i < 4; i++) {
        if (params->nunTriggers[i] != 0 && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->nunTriggers[i])) {
            int line = rand() % 3;

            if (line == 0) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x10F);
                SHOW_HELP(D_L23_002423D8, -0x10F, 0);
            } else if (line == 1) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x10D);
                SHOW_HELP(D_L23_00242498, -0x10D, 0);
            } else if (line == 2) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x10E);
                SHOW_HELP(D_L23_002424B8, -0x10E, 0);
            }
            params->nunTriggers[i] = 0;
        }
    }
    if (!HUDHELP_WasShown__Fi(-0xBB) && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->punchTrigger)) {
        SHOW_HELP(D_L23_002424D8, -0xBB, 1);
    }
    if (params->lessonTrigger != 0 && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->lessonTrigger)) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x113);
        SHOW_HELP(D_L23_002424E8, -0x113, 0);
        params->lessonTrigger = 0;
    }
    if (params->lessonTrigger2 != 0 && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->lessonTrigger2)) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x113);
        SHOW_HELP(D_L23_002424E8, -0x113, 0);
        params->lessonTrigger2 = 0;
    }
}
