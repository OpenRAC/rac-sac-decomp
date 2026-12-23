/* CardTriviaEvent2_Update__FP4Mobyf -- 6208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the second trivia round of the high stakes card game: opens the
 * centre, asks questions six to ten one after another, shocks the losers of
 * each question, and closes the centre once the last answer is judged.
 */
typedef struct VEC3 {
    float x;                                     /* 0x00 */
    float y;                                     /* 0x04 */
    float z;                                     /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                                    /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode;                          /* 0x45 */
    unsigned char phase;                         /* 0x46 */
    char pad_47[0x54 - 0x47];
    void *params;                                /* 0x54 */
    void *state;                                 /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;                          /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                                 /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                                  /* 0x260 */
    char pad_264[0x274 - 0x264];
    float health;                                /* 0x274 */
    float maxHealth;                             /* 0x278 */
} PLAYER;

typedef struct TriviaParams {
    Moby *controller;                            /* 0x00 */
    Moby *trigger;                               /* 0x04 */
} TriviaParams;

typedef struct TriviaState {
    int effects;                                 /* 0x00 */
    float pulse;                                 /* 0x04 */
    int answeredWrong;                           /* 0x08 */
} TriviaState;

/* A C++ bool returned by value. */
typedef struct BoolResult {
    unsigned char value;                         /* 0x00 */
} BoolResult;

struct EffectCallbackManager;
struct TimedButtonControllerSectionInfo;
struct SectionInput;
struct OrbnauticusConfig;

extern PLAYER *g_pActivePlayer;
extern unsigned char G_highStakes_SkipFowardToArena2;
extern const struct TimedButtonControllerSectionInfo D_L15_00296F60[];
extern const struct SectionInput D_L15_00296A70[];
extern const struct OrbnauticusConfig D_L15_00296F80;
extern const VEC3 D_L15_00296F90;
extern float D_L15_00296F78;
extern const char D_L15_00293CB8[];
extern const char D_L15_00293CD8[];
extern const char D_L15_00293E68[];
extern const char D_L15_00293E78[];
extern const char D_L15_00293E88[];
extern const char D_L15_00293E98[];
extern const char D_L15_00293EA8[];
extern const char D_L15_00293EB8[];
extern const char D_L15_00293EC8[];
extern const char D_L15_00293ED8[];
extern const char D_L15_00293EE8[];
extern const char D_L15_00293EF8[];
extern const char D_L15_00293F08[];
extern const char D_L15_00293F18[];
extern const char D_L15_00293F28[];
extern const char D_L15_00293F38[];
extern const char D_L15_00293F50[];

extern void PostAnimCallback__21EffectCallbackManagerP4Moby(struct EffectCallbackManager *self, Moby *object);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(void *player, float amount, int type, int strength, const void *pos, void *param, void *moby, int flag);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Orbnauticus_Spawn__FP4MobyPC17OrbnauticusConfig(Moby *moby, const struct OrbnauticusConfig *config);
extern Moby *SexyBot_GetInstance__Fv(void);
extern Moby *ArabRussian_ArabGetInstance__Fv(void);
extern Moby *ArabRussian_RussianGetInstance__Fv(void);
extern int LevelMusic_IsVOPlaying__Fv(void);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern int TimedButtonController_IsPlayerSucceeding__FP4Moby(Moby *controller);
extern void TimedButtonController_ResetCounts__FP4Moby(Moby *controller);
extern void CardTriviaEvent2_PlayClankWrongVO__Fv(void);
extern int Lvl05CardGameController_CanActivate__FP4MobyT0(Moby *controller, Moby *trigger);
extern int Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *controller, const struct TimedButtonControllerSectionInfo *sections, const struct SectionInput *inputs, unsigned char count);
extern int Lvl05CardGameController_OpenCenter__Fv(void);
extern int Lvl05CardGameController_CloseCenter__Fv(void);
extern void Lvl05CardGameController_SwitchToTableCam__Fv(void);
extern void Lvl05CardGameController_SwitchToWideCam__Fv(void);
extern void Lvl05CardGameController_Look__F10l5cgc_look(int look);
extern void Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(int texture, float alpha);
extern void Lvl05CardGameController_Shock__FP4Moby(Moby *victim);
extern void Lvl05CardGameController_PlayQuizDing__FPC4VEC3(const VEC3 *pos);
extern void Lvl05CardGameController_PlayQuizCorrect__FPC4VEC3(const VEC3 *pos);
extern void Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(const VEC3 *pos);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

#define DRAW_DIAGRAM(texture, alpha) \
    Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(texture, alpha)

static __inline__ unsigned char IsPlayerDead(void)
{
    return g_pActivePlayer->health <= 0.0f;
}

static __inline__ void HurtPlayer(PLAYER *player, Moby *self)
{
    PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(
        player, player->maxHealth * D_L15_00296F78 * 0.2f, 0, 1, &self->pos, 0, self, 0);
    if (IsPlayerDead()) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0xA, 0.125f, 0, 1, 0.0f);
    } else {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x75, 0.125f, 0, 1, 0.0f);
    }
}

/* The controller is running once it is active and past its first two modes. */
static __inline__ BoolResult IsControllerRunning(Moby *controller)
{
    BoolResult running;

    running.value = 0;
    if (controller->flags & 1) {
        running.value = controller->mode >= 2;
    }
    return running;
}

static __inline__ int IsControllerDone(Moby *controller)
{
    return controller->mode == 5;
}

static __inline__ void SetArabMode(int mode)
{
    ArabRussian_ArabGetInstance__Fv()->mode = mode;
    ArabRussian_ArabGetInstance__Fv()->phase = 0;
}

static __inline__ void SetRussianMode(int mode)
{
    ArabRussian_RussianGetInstance__Fv()->mode = mode;
    ArabRussian_RussianGetInstance__Fv()->phase = 0;
}

static __inline__ void SetSexyBotMode(int mode)
{
    SexyBot_GetInstance__Fv()->mode = mode;
    SexyBot_GetInstance__Fv()->phase = 0;
}

static __inline__ void ReleaseContestants(void)
{
    SetArabMode(6);
    SetRussianMode(6);
    SetSexyBotMode(5);
}

void CardTriviaEvent2_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    TriviaParams *params = self->params;
    TriviaState *state = self->state;
    Moby *controller = params->controller;

    self->timer += dt;
    PostAnimCallback__21EffectCallbackManagerP4Moby((struct EffectCallbackManager *)state, self);

    if (G_highStakes_SkipFowardToArena2
        && Lvl05CardGameController_CanActivate__FP4MobyT0(controller, params->trigger)) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    state->pulse += dt;
    if (state->pulse > 1.0f) {
        state->pulse = 0.0f;
    }

    switch (self->mode) {
    case 0:
        if (self->phase == 0) {
            if (Lvl05CardGameController_CanActivate__FP4MobyT0(controller, params->trigger)
                && Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                       controller, D_L15_00296F60, D_L15_00296A70, 6)) {
                self->phase = 1;
            }
        } else {
            if (IsControllerRunning(controller).value) {
                self->mode = 1;
                self->phase = 0;
                self->timer = 0.0f;
            }
        }
        break;

    case 1:
        if (self->phase == 0) {
            if (Lvl05CardGameController_OpenCenter__Fv()) {
                Orbnauticus_Spawn__FP4MobyPC17OrbnauticusConfig(self, &D_L15_00296F80);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (self->timer >= 4.65f) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x147);
                SHOW_HELP(D_L15_00293E68, -0x147);
                Lvl05CardGameController_SwitchToTableCam__Fv();
                Lvl05CardGameController_Look__F10l5cgc_look(2);
                self->phase = 2;
            }
        } else {
            if (self->timer >= 7.8f) {
                self->mode = 2;
                self->phase = 0;
                self->timer = 0.0f;
                HUDHELP_ForgetHelpWasShown__Fi(-0x13E);
                SHOW_HELP(D_L15_00293E78, -0x13E);
                Lvl05CardGameController_PlayQuizDing__FPC4VEC3(&D_L15_00296F90);
            }
        }
        break;

    case 2:
        if (IsControllerDone(controller)) {
            int result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);

            if (result == 2) {
                return;
            }
            Lvl05CardGameController_SwitchToWideCam__Fv();
            if (result == 0) {
                self->mode = 3;
            } else {
                self->mode = 4;
            }
            DRAW_DIAGRAM(0x7B, state->pulse);
            self->timer = 0.0f;
            self->phase = 0;
        } else if (self->phase == 0) {
            DRAW_DIAGRAM(0x145, state->pulse);
            if (self->timer >= 4.0f && !LevelMusic_IsVOPlaying__Fv()) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x14E);
                SHOW_HELP(D_L15_00293E88, -0x14E);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            DRAW_DIAGRAM(0x145, state->pulse);
            if (self->timer >= 6.5f && !LevelMusic_IsVOPlaying__Fv()) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x148);
                SHOW_HELP(D_L15_00293E98, -0x148);
                Lvl05CardGameController_Shock__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                SetArabMode(6);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            DRAW_DIAGRAM(0x145, state->pulse);
            if (self->timer >= 9.0f && !LevelMusic_IsVOPlaying__Fv()) {
                Lvl05CardGameController_Shock__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                SetRussianMode(6);
                state->answeredWrong = TimedButtonController_IsPlayerSucceeding__FP4Moby(controller);
                TimedButtonController_ResetCounts__FP4Moby(controller);
                if (state->answeredWrong == 0) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x130);
                    SHOW_HELP(D_L15_00293EA8, -0x130);
                } else {
                    Lvl05CardGameController_SwitchToWideCam__Fv();
                    CardTriviaEvent2_PlayClankWrongVO__Fv();
                }
                self->phase = 3;
            }
        } else if (self->phase == 3) {
            DRAW_DIAGRAM(0x145, state->pulse);
            if (self->timer >= 10.0f && !LevelMusic_IsVOPlaying__Fv()) {
                if (state->answeredWrong == 0) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x138);
                    SHOW_HELP(D_L15_00293CD8, -0x138);
                    Lvl05CardGameController_PlayQuizCorrect__FPC4VEC3(&D_L15_00296F90);
                    Lvl05CardGameController_Shock__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                    Lvl05CardGameController_Shock__FP4Moby(SexyBot_GetInstance__Fv());
                    Lvl05CardGameController_Shock__FP4Moby(ArabRussian_RussianGetInstance__Fv());
                    ReleaseContestants();
                } else {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x139);
                    SHOW_HELP(D_L15_00293CB8, -0x139);
                    Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(&D_L15_00296F90);
                    Lvl05CardGameController_Shock__FP4Moby(player->moby);
                    HurtPlayer(player, self);
                }
                self->phase = 4;
            }
        } else if (self->phase == 4) {
            if (!IsPlayerDead() && self->timer >= 11.15f && !LevelMusic_IsVOPlaying__Fv()) {
                Lvl05CardGameController_SwitchToTableCam__Fv();
                Lvl05CardGameController_PlayQuizDing__FPC4VEC3(&D_L15_00296F90);
                DRAW_DIAGRAM(0xE5, state->pulse);
                HUDHELP_ForgetHelpWasShown__Fi(-0x13F);
                SHOW_HELP(D_L15_00293EB8, -0x13F);
                self->phase = 5;
            }
        } else if (self->phase == 5) {
            DRAW_DIAGRAM(0xE5, state->pulse);
            if (self->timer >= 19.0f && !LevelMusic_IsVOPlaying__Fv()) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x149);
                SHOW_HELP(D_L15_00293EC8, -0x149);
                self->phase = 6;
            }
        } else if (self->phase == 6) {
            DRAW_DIAGRAM(0xE5, state->pulse);
            if (self->timer >= 20.5f && !LevelMusic_IsVOPlaying__Fv()) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x139);
                SHOW_HELP(D_L15_00293CB8, -0x139);
                Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(&D_L15_00296F90);
                self->phase = 7;
            }
        } else if (self->phase == 7) {
            DRAW_DIAGRAM(0xE5, state->pulse);
            if (self->timer >= 22.0f && !LevelMusic_IsVOPlaying__Fv()) {
                Lvl05CardGameController_Shock__FP4Moby(ArabRussian_RussianGetInstance__Fv());
                SetRussianMode(6);
                state->answeredWrong = TimedButtonController_IsPlayerSucceeding__FP4Moby(controller);
                TimedButtonController_ResetCounts__FP4Moby(controller);
                if (state->answeredWrong == 0) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x131);
                    SHOW_HELP(D_L15_00293ED8, -0x131);
                    self->phase = 9;
                } else {
                    self->phase = 8;
                }
            }
        } else if (self->phase == 8) {
            DRAW_DIAGRAM(0xE5, state->pulse);
            if (self->timer >= 24.5f && !LevelMusic_IsVOPlaying__Fv()) {
                Lvl05CardGameController_SwitchToWideCam__Fv();
                CardTriviaEvent2_PlayClankWrongVO__Fv();
                self->phase = 9;
            }
        } else if (self->phase == 9) {
            DRAW_DIAGRAM(0xE5, state->pulse);
            if (self->timer >= 26.0f && !LevelMusic_IsVOPlaying__Fv()) {
                if (state->answeredWrong == 0) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x138);
                    SHOW_HELP(D_L15_00293CD8, -0x138);
                    Lvl05CardGameController_PlayQuizCorrect__FPC4VEC3(&D_L15_00296F90);
                    Lvl05CardGameController_Shock__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                    Lvl05CardGameController_Shock__FP4Moby(SexyBot_GetInstance__Fv());
                    Lvl05CardGameController_Shock__FP4Moby(ArabRussian_RussianGetInstance__Fv());
                    ReleaseContestants();
                } else {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x139);
                    SHOW_HELP(D_L15_00293CB8, -0x139);
                    Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(&D_L15_00296F90);
                    Lvl05CardGameController_Shock__FP4Moby(player->moby);
                    HurtPlayer(player, self);
                }
                self->phase = 10;
            }
        } else if (self->phase == 10) {
            if (!IsPlayerDead()) {
                DRAW_DIAGRAM(0xE5, state->pulse);
                if (self->timer >= 27.5f && !LevelMusic_IsVOPlaying__Fv()) {
                    Lvl05CardGameController_SwitchToTableCam__Fv();
                    Lvl05CardGameController_PlayQuizDing__FPC4VEC3(&D_L15_00296F90);
                    HUDHELP_ForgetHelpWasShown__Fi(-0x140);
                    SHOW_HELP(D_L15_00293EE8, -0x140);
                    self->phase = 11;
                }
            }
        } else if (self->phase == 11) {
            DRAW_DIAGRAM(0xD2, 255.0f);
            if (self->timer >= 28.5f) {
                self->phase = 12;
            }
        } else if (self->phase == 12) {
            DRAW_DIAGRAM(0xD3, 255.0f);
            if (self->timer >= 29.0f) {
                self->phase = 13;
            }
        } else if (self->phase == 13) {
            DRAW_DIAGRAM(0xD4, 255.0f);
            if (self->timer >= 30.0f) {
                self->phase = 14;
            }
        } else if (self->phase == 14) {
            DRAW_DIAGRAM(0xD5, 255.0f);
            if (self->timer >= 31.0f) {
                self->phase = 15;
            }
        } else if (self->phase == 15) {
            DRAW_DIAGRAM(0xD6, 255.0f);
            if (self->timer >= 32.0f) {
                self->phase = 16;
            }
        } else if (self->phase == 16) {
            DRAW_DIAGRAM(0xD7, 255.0f);
            if (self->timer >= 32.5f && !LevelMusic_IsVOPlaying__Fv()) {
                state->answeredWrong = TimedButtonController_IsPlayerSucceeding__FP4Moby(controller);
                TimedButtonController_ResetCounts__FP4Moby(controller);
                if (state->answeredWrong == 0) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x132);
                    SHOW_HELP(D_L15_00293EF8, -0x132);
                    self->phase = 18;
                } else {
                    self->phase = 17;
                }
            }
        } else if (self->phase == 17) {
            DRAW_DIAGRAM(0xD8, 255.0f);
            if (self->timer >= 35.0f && !LevelMusic_IsVOPlaying__Fv()) {
                Lvl05CardGameController_SwitchToWideCam__Fv();
                CardTriviaEvent2_PlayClankWrongVO__Fv();
                self->phase = 18;
            }
        } else if (self->phase == 18) {
            DRAW_DIAGRAM(0xD8, 255.0f);
            if (self->timer >= 37.0f && !LevelMusic_IsVOPlaying__Fv()) {
                if (state->answeredWrong == 0) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x138);
                    SHOW_HELP(D_L15_00293CD8, -0x138);
                    Lvl05CardGameController_PlayQuizCorrect__FPC4VEC3(&D_L15_00296F90);
                    Lvl05CardGameController_Shock__FP4Moby(SexyBot_GetInstance__Fv());
                    Lvl05CardGameController_Shock__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                    Lvl05CardGameController_Shock__FP4Moby(ArabRussian_RussianGetInstance__Fv());
                    ReleaseContestants();
                } else {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x139);
                    SHOW_HELP(D_L15_00293CB8, -0x139);
                    Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(&D_L15_00296F90);
                    Lvl05CardGameController_Shock__FP4Moby(player->moby);
                    HurtPlayer(player, self);
                }
                self->phase = 19;
            }
        } else if (self->phase == 19) {
            if (!IsPlayerDead()) {
                if (self->timer <= 38.0f || LevelMusic_IsVOPlaying__Fv()) {
                    DRAW_DIAGRAM(0xD8, state->pulse);
                } else {
                    Lvl05CardGameController_SwitchToTableCam__Fv();
                    Lvl05CardGameController_PlayQuizDing__FPC4VEC3(&D_L15_00296F90);
                    DRAW_DIAGRAM(0x2A, state->pulse);
                    HUDHELP_ForgetHelpWasShown__Fi(-0x141);
                    SHOW_HELP(D_L15_00293F08, -0x141);
                    self->phase = 20;
                }
            }
        } else if (self->phase == 20) {
            DRAW_DIAGRAM(0x2A, state->pulse);
            if (self->timer >= 44.5f && !LevelMusic_IsVOPlaying__Fv()) {
                state->answeredWrong = TimedButtonController_IsPlayerSucceeding__FP4Moby(controller);
                TimedButtonController_ResetCounts__FP4Moby(controller);
                if (state->answeredWrong == 0) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x133);
                    SHOW_HELP(D_L15_00293F18, -0x133);
                    self->phase = 22;
                } else {
                    self->phase = 21;
                }
            }
        } else if (self->phase == 21) {
            DRAW_DIAGRAM(0x2A, state->pulse);
            if (self->timer >= 49.0f && !LevelMusic_IsVOPlaying__Fv()) {
                Lvl05CardGameController_SwitchToWideCam__Fv();
                CardTriviaEvent2_PlayClankWrongVO__Fv();
                self->phase = 22;
            }
        } else if (self->phase == 22) {
            DRAW_DIAGRAM(0x2A, state->pulse);
            if (self->timer >= 51.0f && !LevelMusic_IsVOPlaying__Fv()) {
                if (state->answeredWrong == 0) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x138);
                    SHOW_HELP(D_L15_00293CD8, -0x138);
                    Lvl05CardGameController_PlayQuizCorrect__FPC4VEC3(&D_L15_00296F90);
                    Lvl05CardGameController_Shock__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                    Lvl05CardGameController_Shock__FP4Moby(SexyBot_GetInstance__Fv());
                    Lvl05CardGameController_Shock__FP4Moby(ArabRussian_RussianGetInstance__Fv());
                    ReleaseContestants();
                } else {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x139);
                    SHOW_HELP(D_L15_00293CB8, -0x139);
                    Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(&D_L15_00296F90);
                    Lvl05CardGameController_Shock__FP4Moby(player->moby);
                    Lvl05CardGameController_SwitchToWideCam__Fv();
                    HurtPlayer(player, self);
                }
                self->phase = 23;
            }
        } else if (self->phase == 23) {
            if (!IsPlayerDead()) {
                if (self->timer <= 53.0f || LevelMusic_IsVOPlaying__Fv()) {
                    DRAW_DIAGRAM(0x2A, state->pulse);
                } else {
                    Lvl05CardGameController_SwitchToTableCam__Fv();
                    Lvl05CardGameController_PlayQuizDing__FPC4VEC3(&D_L15_00296F90);
                    HUDHELP_ForgetHelpWasShown__Fi(-0x142);
                    SHOW_HELP(D_L15_00293F28, -0x142);
                    DRAW_DIAGRAM(0x7B, state->pulse);
                    self->phase = 24;
                }
            }
        } else if (self->phase == 24) {
            DRAW_DIAGRAM(0x7B, state->pulse);
        }
        break;

    case 3:
        if (self->phase == 0) {
            DRAW_DIAGRAM(0x7B, state->pulse);
            if (self->timer > 1.0f && !LevelMusic_IsVOPlaying__Fv()) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x135);
                SHOW_HELP(D_L15_00293F38, -0x135);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (self->timer > 4.0f && !LevelMusic_IsVOPlaying__Fv()) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x138);
                SHOW_HELP(D_L15_00293CD8, -0x138);
                Lvl05CardGameController_PlayQuizCorrect__FPC4VEC3(&D_L15_00296F90);
                Lvl05CardGameController_Shock__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                Lvl05CardGameController_Shock__FP4Moby(SexyBot_GetInstance__Fv());
                Lvl05CardGameController_Shock__FP4Moby(ArabRussian_RussianGetInstance__Fv());
                ReleaseContestants();
                self->phase = 2;
            }
        } else if (Lvl05CardGameController_CloseCenter__Fv()) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;

    case 4:
        if (self->phase == 0) {
            DRAW_DIAGRAM(0x7B, state->pulse);
            if (self->timer > 1.0f && !LevelMusic_IsVOPlaying__Fv()) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x134);
                SHOW_HELP(D_L15_00293F50, -0x134);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (self->timer > 4.0f && !LevelMusic_IsVOPlaying__Fv()) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x139);
                SHOW_HELP(D_L15_00293CB8, -0x139);
                Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(&D_L15_00296F90);
                Lvl05CardGameController_Shock__FP4Moby(player->moby);
                HurtPlayer(player, self);
                self->phase = 2;
            }
        } else if (!IsPlayerDead() && Lvl05CardGameController_CloseCenter__Fv()) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}
