/* CardTriviaEvent_Update__FP4Mobyf -- 6464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the trivia round of the card game: opens the table, plays the five
 * questions with their answers and voice lines, shocks or damages the loser,
 * and removes the event once the table has closed again.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47[0xD];
    void *params;           /* 0x54 */
    void *state;            /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;     /* 0x64 */
    char pad_68[0x8];
    float timer;            /* 0x70 */
} Moby;

typedef struct CardTriviaParams {
    Moby *controller;       /* 0x00 */
    Moby *activator;        /* 0x04 */
} CardTriviaParams;

typedef struct CardTriviaState {
    int unk_00;
    float diagramTime;      /* 0x04 */
    int playerSucceeding;   /* 0x08 */
} CardTriviaState;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;             /* 0x260 */
    char pad_264[0x10];
    float health;           /* 0x274 */
    float maxHealth;        /* 0x278 */
} PLAYER;

typedef struct BoolResult {
    unsigned char value;
} BoolResult;

extern PLAYER *g_pActivePlayer;
extern unsigned char G_highStakes_SkipFowardToArena1;
extern const char D_L15_00296F08[];
extern const char D_L15_00296A50[];
extern const char D_L15_00296F28[];
extern const VEC3 D_L15_00296F38;
extern float D_L15_00296F20;

extern const char D_L15_00293C70[];
extern const char D_L15_00293C88[];
extern const char D_L15_00293C98[];
extern const char D_L15_00293CA8[];
extern const char D_L15_00293CB8[];
extern const char D_L15_00293CC8[];
extern const char D_L15_00293CD8[];
extern const char D_L15_00293CE8[];
extern const char D_L15_00293CF8[];
extern const char D_L15_00293D08[];
extern const char D_L15_00293D18[];
extern const char D_L15_00293D28[];
extern const char D_L15_00293D38[];
extern const char D_L15_00293D48[];
extern const char D_L15_00293D58[];
extern const char D_L15_00293D68[];
extern const char D_L15_00293D80[];

extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *self, Moby *object);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern Moby *SexyBot_GetInstance__Fv(void);
extern Moby *ArabRussian_ArabGetInstance__Fv(void);
extern Moby *ArabRussian_RussianGetInstance__Fv(void);
extern void PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(PLAYER *player, float amount, int type, int strength, const void *pos, const void *dir, Moby *moby, int flag);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int Lvl05CardGameController_CanActivate__FP4MobyT0(Moby *controller, Moby *activator);
extern int Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *controller, const void *sections, const void *inputs, unsigned char count);
extern int Lvl05CardGameController_OpenCenter__Fv(void);
extern int Lvl05CardGameController_CloseCenter__Fv(void);
extern void Orbnauticus_Spawn__FP4MobyPC17OrbnauticusConfig(Moby *parent, const void *config);
extern void Lvl05CardGameController_SwitchToTableCam__Fv(void);
extern void Lvl05CardGameController_SwitchToWideCam__Fv(void);
extern void Lvl05CardGameController_Look__F10l5cgc_look(int look);
extern void Lvl05CardGameController_PlayQuizDing__FPC4VEC3(const VEC3 *pos);
extern void Lvl05CardGameController_PlayQuizCorrect__FPC4VEC3(const VEC3 *pos);
extern void Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(const VEC3 *pos);
extern void Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(int texture, float time);
extern void Lvl05CardGameController_Shock__FP4Moby(Moby *target);
extern int LevelMusic_IsVOPlaying__Fv(void);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern int TimedButtonController_IsPlayerSucceeding__FP4Moby(Moby *controller);
extern void TimedButtonController_ResetCounts__FP4Moby(Moby *controller);
extern void CardTriviaEvent_PlayClankWrongVO__Fv(void);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

static __inline__ unsigned char IsPlayerDead(PLAYER *player)
{
    return player->health <= 0.0f;
}

static __inline__ void SetArabMode(unsigned char mode)
{
    ArabRussian_ArabGetInstance__Fv()->mode = mode;
    ArabRussian_ArabGetInstance__Fv()->phase = 0;
}

static __inline__ void SetRussianMode(unsigned char mode)
{
    ArabRussian_RussianGetInstance__Fv()->mode = mode;
    ArabRussian_RussianGetInstance__Fv()->phase = 0;
}

static __inline__ void SetSexyBotMode(unsigned char mode)
{
    SexyBot_GetInstance__Fv()->mode = mode;
    SexyBot_GetInstance__Fv()->phase = 0;
}

/* The controller is running once it is active and past its first two modes. */
static __inline__ BoolResult IsControllerReady(Moby *controller)
{
    BoolResult ready;

    ready.value = 0;
    if (controller->flags & 1)
        ready.value = controller->mode >= 2;
    return ready;
}

static __inline__ unsigned char IsControllerFinished(Moby *controller)
{
    return controller->mode == 5;
}

void CardTriviaEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    CardTriviaParams *params = self->params;
    CardTriviaState *state = self->state;
    Moby *controller = params->controller;
    int result;

    self->timer += dt;
    if (G_highStakes_SkipFowardToArena1) {
        if (Lvl05CardGameController_CanActivate__FP4MobyT0(controller, params->activator)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
    }

    PostAnimCallback__21EffectCallbackManagerP4Moby(state, self);
    state->diagramTime += dt;
    if (state->diagramTime > 1.0f)
        state->diagramTime = 0.0f;

    switch (self->mode) {
    case 0:
        if (self->phase == 0) {
            if (Lvl05CardGameController_CanActivate__FP4MobyT0(controller, params->activator)) {
                if (Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(controller, D_L15_00296F08, D_L15_00296A50, 2))
                    self->phase = 1;
            }
        } else {
            if (IsControllerReady(controller).value) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x145);
                SHOW_HELP(D_L15_00293C70, -0x145);
                self->mode = 1;
                self->phase = 0;
                self->timer = 0.0f;
            }
        }
        break;
    case 1:
        if (self->phase == 0) {
            if (Lvl05CardGameController_OpenCenter__Fv()) {
                Orbnauticus_Spawn__FP4MobyPC17OrbnauticusConfig(self, D_L15_00296F28);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (self->timer >= 4.0f) {
                Lvl05CardGameController_SwitchToTableCam__Fv();
                Lvl05CardGameController_Look__F10l5cgc_look(2);
                HUDHELP_ForgetHelpWasShown__Fi(-0x14A);
                SHOW_HELP(D_L15_00293C88, -0x14A);
                self->phase = 2;
            }
        } else if (self->timer >= 11.5f) {
            self->mode = 2;
            self->phase = 0;
            self->timer = 0.0f;
            HUDHELP_ForgetHelpWasShown__Fi(-0x137);
            SHOW_HELP(D_L15_00293C98, -0x137);
            Lvl05CardGameController_PlayQuizDing__FPC4VEC3(&D_L15_00296F38);
        }
        break;
    case 2:
        if (IsControllerFinished(controller)) {
            result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);
            if (result != 2) {
                Lvl05CardGameController_SwitchToWideCam__Fv();
                self->mode = result == 0 ? 3 : 4;
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x127, state->diagramTime);
                self->timer = 0.0f;
                self->phase = 0;
            }
        } else {
            if (self->phase == 0) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x135, state->diagramTime);
                if (self->timer >= 6.0f && !LevelMusic_IsVOPlaying__Fv()) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x14B);
                    SHOW_HELP(D_L15_00293CA8, -0x14B);
                    self->phase = 1;
                }
            } else if (self->phase == 1) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x135, state->diagramTime);
                if (self->timer >= 9.0f && !LevelMusic_IsVOPlaying__Fv()) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x139);
                    SHOW_HELP(D_L15_00293CB8, -0x139);
                    Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(&D_L15_00296F38);
                    self->phase = 2;
                }
            } else if (self->phase == 2) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x135, state->diagramTime);
                if (self->timer >= 10.0f && !LevelMusic_IsVOPlaying__Fv()) {
                    Lvl05CardGameController_Shock__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                    SetArabMode(6);
                    state->playerSucceeding = TimedButtonController_IsPlayerSucceeding__FP4Moby(controller);
                    TimedButtonController_ResetCounts__FP4Moby(controller);
                    if (!state->playerSucceeding) {
                        HUDHELP_ForgetHelpWasShown__Fi(-0x129);
                        SHOW_HELP(D_L15_00293CC8, -0x129);
                        self->phase = 4;
                    } else {
                        self->phase = 3;
                    }
                }
            } else if (self->phase == 3) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x135, state->diagramTime);
                if (self->timer >= 11.5f && !LevelMusic_IsVOPlaying__Fv()) {
                    Lvl05CardGameController_SwitchToWideCam__Fv();
                    CardTriviaEvent_PlayClankWrongVO__Fv();
                    self->phase = 4;
                }
            } else if (self->phase == 4) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x135, state->diagramTime);
                if (self->timer >= 13.0f && !LevelMusic_IsVOPlaying__Fv()) {
                    if (!state->playerSucceeding) {
                        HUDHELP_ForgetHelpWasShown__Fi(-0x138);
                        SHOW_HELP(D_L15_00293CD8, -0x138);
                        Lvl05CardGameController_PlayQuizCorrect__FPC4VEC3(&D_L15_00296F38);
                        Lvl05CardGameController_Shock__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                        Lvl05CardGameController_Shock__FP4Moby(SexyBot_GetInstance__Fv());
                        Lvl05CardGameController_Shock__FP4Moby(ArabRussian_RussianGetInstance__Fv());
                        SetArabMode(6);
                        SetRussianMode(6);
                        SetSexyBotMode(5);
                    } else {
                        HUDHELP_ForgetHelpWasShown__Fi(-0x139);
                        SHOW_HELP(D_L15_00293CB8, -0x139);
                        Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(&D_L15_00296F38);
                        Lvl05CardGameController_Shock__FP4Moby(player->moby);
                        PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, player->maxHealth * D_L15_00296F20 * 0.2f, 0, 1, &self->pos, 0, self, 0);
                        if (IsPlayerDead(g_pActivePlayer))
                            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0xA, 0.125f, 0, 1, 0.0f);
                        else
                            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x75, 0.125f, 0, 1, 0.0f);
                    }
                    self->phase = 5;
                }
            } else if (self->phase == 5) {
                if (!IsPlayerDead(g_pActivePlayer)) {
                    if (self->timer <= 14.0f || LevelMusic_IsVOPlaying__Fv()) {
                        Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x135, state->diagramTime);
                    } else {
                        Lvl05CardGameController_SwitchToTableCam__Fv();
                        Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x134, state->diagramTime);
                        Lvl05CardGameController_PlayQuizDing__FPC4VEC3(&D_L15_00296F38);
                        HUDHELP_ForgetHelpWasShown__Fi(-0x13A);
                        SHOW_HELP(D_L15_00293CE8, -0x13A);
                        self->phase = 6;
                    }
                }
            } else if (self->phase == 6) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x134, state->diagramTime);
                if (self->timer >= 22.0f && !LevelMusic_IsVOPlaying__Fv()) {
                    state->playerSucceeding = TimedButtonController_IsPlayerSucceeding__FP4Moby(controller);
                    TimedButtonController_ResetCounts__FP4Moby(controller);
                    if (!state->playerSucceeding) {
                        HUDHELP_ForgetHelpWasShown__Fi(-0x12A);
                        SHOW_HELP(D_L15_00293CF8, -0x12A);
                        self->phase = 8;
                    } else {
                        self->phase = 7;
                    }
                }
            } else if (self->phase == 7) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x134, state->diagramTime);
                if (self->timer >= 24.5f && !LevelMusic_IsVOPlaying__Fv()) {
                    Lvl05CardGameController_SwitchToWideCam__Fv();
                    CardTriviaEvent_PlayClankWrongVO__Fv();
                    self->phase = 8;
                }
            } else if (self->phase == 8) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x134, state->diagramTime);
                if (self->timer >= 26.5f && !LevelMusic_IsVOPlaying__Fv()) {
                    if (!state->playerSucceeding) {
                        HUDHELP_ForgetHelpWasShown__Fi(-0x138);
                        SHOW_HELP(D_L15_00293CD8, -0x138);
                        Lvl05CardGameController_PlayQuizCorrect__FPC4VEC3(&D_L15_00296F38);
                        Lvl05CardGameController_Shock__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                        Lvl05CardGameController_Shock__FP4Moby(SexyBot_GetInstance__Fv());
                        Lvl05CardGameController_Shock__FP4Moby(ArabRussian_RussianGetInstance__Fv());
                        SetArabMode(6);
                        SetRussianMode(6);
                        SetSexyBotMode(5);
                    } else {
                        HUDHELP_ForgetHelpWasShown__Fi(-0x139);
                        SHOW_HELP(D_L15_00293CB8, -0x139);
                        Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(&D_L15_00296F38);
                        Lvl05CardGameController_Shock__FP4Moby(player->moby);
                        PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, player->maxHealth * D_L15_00296F20 * 0.2f, 0, 1, &self->pos, 0, self, 0);
                        if (IsPlayerDead(g_pActivePlayer))
                            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0xA, 0.125f, 0, 1, 0.0f);
                        else
                            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x75, 0.125f, 0, 1, 0.0f);
                    }
                    self->phase = 9;
                }
            } else if (self->phase == 9) {
                if (!IsPlayerDead(g_pActivePlayer)) {
                    Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x134, state->diagramTime);
                    if (self->timer >= 27.5f && !LevelMusic_IsVOPlaying__Fv()) {
                        Lvl05CardGameController_SwitchToTableCam__Fv();
                        HUDHELP_ForgetHelpWasShown__Fi(-0x13B);
                        SHOW_HELP(D_L15_00293D08, -0x13B);
                        Lvl05CardGameController_PlayQuizDing__FPC4VEC3(&D_L15_00296F38);
                        self->phase = 10;
                    }
                }
            } else if (self->phase == 10) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0xD2, 255.0f);
                if (self->timer >= 28.5f)
                    self->phase = 11;
            } else if (self->phase == 11) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0xD3, 255.0f);
                if (self->timer >= 29.0f)
                    self->phase = 12;
            } else if (self->phase == 12) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0xD4, 255.0f);
                if (self->timer >= 29.5f)
                    self->phase = 13;
            } else if (self->phase == 13) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0xD5, 255.0f);
                if (self->timer >= 30.0f)
                    self->phase = 14;
            } else if (self->phase == 14) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0xD6, 255.0f);
                if (self->timer >= 30.5f)
                    self->phase = 15;
            } else if (self->phase == 15) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0xD7, 255.0f);
                if (self->timer >= 31.0f && !LevelMusic_IsVOPlaying__Fv()) {
                    state->playerSucceeding = TimedButtonController_IsPlayerSucceeding__FP4Moby(controller);
                    TimedButtonController_ResetCounts__FP4Moby(controller);
                    if (!state->playerSucceeding) {
                        HUDHELP_ForgetHelpWasShown__Fi(-0x12B);
                        SHOW_HELP(D_L15_00293D18, -0x12B);
                        self->phase = 17;
                    } else {
                        self->phase = 16;
                    }
                }
            } else if (self->phase == 16) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0xD8, 255.0f);
                if (self->timer >= 33.5f && !LevelMusic_IsVOPlaying__Fv()) {
                    Lvl05CardGameController_SwitchToWideCam__Fv();
                    CardTriviaEvent_PlayClankWrongVO__Fv();
                    self->phase = 17;
                }
            } else if (self->phase == 17) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0xD8, 255.0f);
                if (self->timer >= 36.0f && !LevelMusic_IsVOPlaying__Fv()) {
                    if (!state->playerSucceeding) {
                        HUDHELP_ForgetHelpWasShown__Fi(-0x138);
                        SHOW_HELP(D_L15_00293CD8, -0x138);
                        Lvl05CardGameController_PlayQuizCorrect__FPC4VEC3(&D_L15_00296F38);
                        Lvl05CardGameController_Shock__FP4Moby(SexyBot_GetInstance__Fv());
                        Lvl05CardGameController_Shock__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                        Lvl05CardGameController_Shock__FP4Moby(ArabRussian_RussianGetInstance__Fv());
                        SetArabMode(6);
                        SetRussianMode(6);
                        SetSexyBotMode(5);
                    } else {
                        HUDHELP_ForgetHelpWasShown__Fi(-0x139);
                        SHOW_HELP(D_L15_00293CB8, -0x139);
                        Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(&D_L15_00296F38);
                        Lvl05CardGameController_Shock__FP4Moby(player->moby);
                        PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, player->maxHealth * D_L15_00296F20 * 0.2f, 0, 1, &self->pos, 0, self, 0);
                        if (IsPlayerDead(g_pActivePlayer))
                            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0xA, 0.125f, 0, 1, 0.0f);
                        else
                            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x75, 0.125f, 0, 1, 0.0f);
                    }
                    self->phase = 18;
                }
            } else if (self->phase == 18) {
                if (!IsPlayerDead(g_pActivePlayer)) {
                    if (self->timer <= 37.15f || LevelMusic_IsVOPlaying__Fv()) {
                        Lvl05CardGameController_SwitchToTableCam__Fv();
                        Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0xD8, state->diagramTime);
                    } else {
                        Lvl05CardGameController_PlayQuizDing__FPC4VEC3(&D_L15_00296F38);
                        Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x131, state->diagramTime);
                        HUDHELP_ForgetHelpWasShown__Fi(-0x13C);
                        SHOW_HELP(D_L15_00293D28, -0x13C);
                        SetSexyBotMode(2);
                        self->phase = 19;
                    }
                }
            } else if (self->phase == 19) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x131, state->diagramTime);
                if (self->timer >= 43.5f && !LevelMusic_IsVOPlaying__Fv()) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x14C);
                    SHOW_HELP(D_L15_00293D38, -0x14C);
                    self->phase = 20;
                }
            } else if (self->phase == 20) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x131, state->diagramTime);
                if (self->timer >= 46.0f && !LevelMusic_IsVOPlaying__Fv()) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x139);
                    SHOW_HELP(D_L15_00293CB8, -0x139);
                    Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(&D_L15_00296F38);
                    self->phase = 21;
                }
            } else if (self->phase == 21) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x131, state->diagramTime);
                if (self->timer >= 48.0f && !LevelMusic_IsVOPlaying__Fv()) {
                    Lvl05CardGameController_Shock__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                    SetArabMode(6);
                    state->playerSucceeding = TimedButtonController_IsPlayerSucceeding__FP4Moby(controller);
                    TimedButtonController_ResetCounts__FP4Moby(controller);
                    if (!state->playerSucceeding) {
                        HUDHELP_ForgetHelpWasShown__Fi(-0x12C);
                        SHOW_HELP(D_L15_00293D48, -0x12C);
                        self->phase = 23;
                    } else {
                        self->phase = 22;
                    }
                }
            } else if (self->phase == 22) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x131, state->diagramTime);
                if (self->timer >= 50.0f && !LevelMusic_IsVOPlaying__Fv()) {
                    Lvl05CardGameController_SwitchToWideCam__Fv();
                    CardTriviaEvent_PlayClankWrongVO__Fv();
                    self->phase = 23;
                }
            } else if (self->phase == 23) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x132, state->diagramTime);
                if (self->timer >= 52.0f && !LevelMusic_IsVOPlaying__Fv()) {
                    if (!state->playerSucceeding) {
                        HUDHELP_ForgetHelpWasShown__Fi(-0x138);
                        SHOW_HELP(D_L15_00293CD8, -0x138);
                        Lvl05CardGameController_PlayQuizCorrect__FPC4VEC3(&D_L15_00296F38);
                        Lvl05CardGameController_Shock__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                        Lvl05CardGameController_Shock__FP4Moby(SexyBot_GetInstance__Fv());
                        Lvl05CardGameController_Shock__FP4Moby(ArabRussian_RussianGetInstance__Fv());
                        SetArabMode(6);
                        SetRussianMode(6);
                        SetSexyBotMode(5);
                    } else {
                        HUDHELP_ForgetHelpWasShown__Fi(-0x139);
                        SHOW_HELP(D_L15_00293CB8, -0x139);
                        Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(&D_L15_00296F38);
                        Lvl05CardGameController_Shock__FP4Moby(player->moby);
                        Lvl05CardGameController_SwitchToWideCam__Fv();
                        PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, player->maxHealth * D_L15_00296F20 * 0.2f, 0, 1, &self->pos, 0, self, 0);
                        if (IsPlayerDead(g_pActivePlayer))
                            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0xA, 0.125f, 0, 1, 0.0f);
                        else
                            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x75, 0.125f, 0, 1, 0.0f);
                    }
                    self->phase = 24;
                }
            } else if (self->phase == 24) {
                if (!IsPlayerDead(g_pActivePlayer)) {
                    if (self->timer <= 53.0f || LevelMusic_IsVOPlaying__Fv()) {
                        Lvl05CardGameController_SwitchToTableCam__Fv();
                        Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x132, state->diagramTime);
                    } else {
                        HUDHELP_ForgetHelpWasShown__Fi(-0x13D);
                        SHOW_HELP(D_L15_00293D58, -0x13D);
                        Lvl05CardGameController_PlayQuizDing__FPC4VEC3(&D_L15_00296F38);
                        Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x127, state->diagramTime);
                        self->phase = 25;
                    }
                }
            } else if (self->phase == 25) {
                Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x127, state->diagramTime);
            }
        }
        break;
    case 3:
        if (self->phase == 0) {
            Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x127, state->diagramTime);
            if (self->timer > 1.0f && !LevelMusic_IsVOPlaying__Fv()) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x12D);
                SHOW_HELP(D_L15_00293D68, -0x12D);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (self->timer > 5.5f && !LevelMusic_IsVOPlaying__Fv()) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x138);
                SHOW_HELP(D_L15_00293CD8, -0x138);
                Lvl05CardGameController_PlayQuizCorrect__FPC4VEC3(&D_L15_00296F38);
                Lvl05CardGameController_Shock__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                Lvl05CardGameController_Shock__FP4Moby(SexyBot_GetInstance__Fv());
                Lvl05CardGameController_Shock__FP4Moby(ArabRussian_RussianGetInstance__Fv());
                SetArabMode(6);
                SetRussianMode(6);
                SetSexyBotMode(5);
                self->phase = 2;
            }
        }
        if (self->timer > 6.5f) {
            if (Lvl05CardGameController_CloseCenter__Fv())
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    case 4:
        if (self->phase == 0) {
            Lvl05CardGameController_DrawDiagram__F16ParticleTexturesf(0x127, state->diagramTime);
            if (self->timer > 1.0f && !LevelMusic_IsVOPlaying__Fv()) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x12E);
                SHOW_HELP(D_L15_00293D80, -0x12E);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (self->timer > 5.5f && !LevelMusic_IsVOPlaying__Fv()) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x139);
                SHOW_HELP(D_L15_00293CB8, -0x139);
                Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(&D_L15_00296F38);
                Lvl05CardGameController_Shock__FP4Moby(player->moby);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (self->timer > 6.5f) {
                Lvl05CardGameController_SwitchToWideCam__Fv();
                PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, player->maxHealth * D_L15_00296F20 * 0.2f, 0, 1, &self->pos, 0, self, 0);
                if (IsPlayerDead(g_pActivePlayer))
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0xA, 0.125f, 0, 1, 0.0f);
                else
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x75, 0.125f, 0, 1, 0.0f);
                self->phase = 3;
            }
        } else if (!IsPlayerDead(g_pActivePlayer)) {
            if (Lvl05CardGameController_CloseCenter__Fv())
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}
