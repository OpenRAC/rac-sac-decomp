/* CardBombEvent_Update__FP4Mobyf -- 4100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the bomb round of the high stakes card game: deals the cards, plays the
 * timed button sequence with its scripted passes, then drops the bomb on the
 * loser and removes the event once the outcome has been shown.
 */

typedef struct MATRIX4 MATRIX4;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct State {
    char pad_00[0x24];
} State;

typedef struct StateMachine {
    State *current;
} StateMachine;

typedef struct Moby Moby;

typedef struct CardBombEventParams {
    Moby *controller;           /* 0x00 */
} CardBombEventParams;

typedef struct CardBombEventState {
    Moby *bomb;                 /* 0x00 */
    int playerSucceeding;       /* 0x04 */
} CardBombEventState;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x45 - 0x40];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x54 - 0x47];
    CardBombEventParams *params; /* 0x54 */
    CardBombEventState *state;  /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                /* 0x70 */
};

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x274 - 0x264];
    float health;               /* 0x274 */
    float maxHealth;            /* 0x278 */
    char pad_27C[0xAB4 - 0x27C];
    StateMachine states;        /* 0xAB4 */
    char pad_AB8[0xCB8 - 0xAB8];
    State stateCardGame;        /* 0xCB8 */
} PLAYER;

/* Shows a help message without any extra options. */
#define SHOW_HELP(text, id, flags) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, flags, 0, 0); \
    } while (0)

extern PLAYER *g_pActivePlayer;
extern unsigned char G_highStakes_SkipFowardToArena1;
extern const char D_L15_002937E8[];     /* "rs_cards_start" */
extern const char D_L15_002937F8[];     /* "sk_zap" */
extern const char D_L15_00293800[];     /* "rs_cards_reveal" */
extern const char D_L15_00293810[];     /* "rs_zap" */
extern const char D_L15_00293818[];     /* "ht_cards_favor" */
extern char D_L15_00296CF8[];           /* controller section info */
extern float D_L15_00296D10;            /* bomb damage, as a share of full health */
extern char g_hss_input_sequences[];

extern Moby **Lvl05CardGameController_GetCards__Fv(void);
extern int Lvl05CardGameController_CanActivate__FP4MobyT0(Moby *controller, Moby *other);
extern void Lvl05CardGameController_DealCards__Fv(void);
extern void Lvl05CardGameController_SwitchToCircleCam__Fv(void);
extern void Lvl05CardGameController_SwitchToTableCam__Fv(void);
extern void Lvl05CardGameController_SwitchToWideCam__Fv(void);
extern void Lvl05CardGameController_Look__F10l5cgc_look(int look);
extern int Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
    Moby *controller, const void *info, const void *inputs, unsigned char flag);
extern MATRIX4 *Lvl05CardGameController_GetArabDrop__Fv(void);
extern MATRIX4 *Lvl05CardGameController_GetClankDrop__Fv(void);
extern MATRIX4 *Lvl05CardGameController_GetRussianDrop__Fv(void);
extern void HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(Moby *card, int type);
extern void HighStakesCard_FlipCard__FP4Moby(Moby *card);
extern void HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(Moby *card, int type, Moby *target);
extern void HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(Moby *card, int type, Moby *target);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern int TimedButtonController_IsPlayerSucceeding__FP4Moby(Moby *controller);
extern void TimedButtonController_ResetCounts__FP4Moby(Moby *controller);
extern Moby *ArabRussian_RussianGetInstance__Fv(void);
extern Moby *ArabRussian_ArabGetInstance__Fv(void);
extern Moby *SexyBot_GetInstance__Fv(void);
extern void CardGameBomb_Explode__FP4Moby(Moby *bomb);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned type, unsigned id, const MATRIX4 *m, int n);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(
    PLAYER *player, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *moby, int flag);

static __inline__ int IsActivePlayerDead(void)
{
    return g_pActivePlayer->health <= 0.0f;
}

/* A C++ bool returned by value. */
typedef struct Bool {
    unsigned char value;
} Bool;

/* True once the button sequence runs and has left its first two modes. */
static __inline__ Bool IsControllerReady(Moby *controller)
{
    Bool ready;

    ready.value = 0;
    if (controller->flags & 1) {
        ready.value = controller->mode >= 2;
    }
    return ready;
}

static __inline__ void SetSexyBotMode(int mode)
{
    SexyBot_GetInstance__Fv()->mode = mode;
    SexyBot_GetInstance__Fv()->phase = 0;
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

void CardBombEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    CardBombEventState *state = self->state;
    Moby *controller = self->params->controller;
    Moby **cards = Lvl05CardGameController_GetCards__Fv();
    MATRIX4 *drop;
    int finished;
    int dead;
    int result;

    if (G_highStakes_SkipFowardToArena1 && Lvl05CardGameController_CanActivate__FP4MobyT0(controller, 0)) {
        int i;

        SetActiveState__12StateMachineP5State(&player->states, &player->stateCardGame);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x71, 0.125f, 0, 1, 0.0f);
        Lvl05CardGameController_DealCards__Fv();
        for (i = 0; i < 5; i++) {
            cards[i]->mode = 6;
        }
        for (; i < 20; i++) {
            cards[i]->mode = 5;
        }
        HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[0], 12);
        HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[1], 3);
        HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[2], 7);
        HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[3], 1);
        HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[4], 2);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    self->timer += dt;
    switch (self->mode) {
    case 0:
        if (self->phase == 0) {
            if (Lvl05CardGameController_CanActivate__FP4MobyT0(controller, 0)) {
                self->phase = 1;
                SetActiveState__12StateMachineP5State(&player->states, &player->stateCardGame);
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x71, 0.125f, 0, 1, 0.0f);
            }
        } else {
            Lvl05CardGameController_SwitchToCircleCam__Fv();
            self->phase = 0;
            self->mode = 1;
            self->timer = 0.0f;
        }
        break;

    case 1:
        if (self->phase == 0) {
            SetRussianMode(3);
            HUDHELP_ForgetHelpWasShown__Fi(-0x143);
            SHOW_HELP(D_L15_002937E8, -0x143, 0xFFFFFFFF);
            Lvl05CardGameController_Look__F10l5cgc_look(5);
            self->phase = 1;
        } else if (self->phase == 1) {
            if (self->timer > 4.0f) {
                player->moby->flags |= 0x20;
            }
            if (self->timer > 5.17f) {
                Lvl05CardGameController_SwitchToTableCam__Fv();
                Lvl05CardGameController_Look__F10l5cgc_look(2);
                SetSexyBotMode(1);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (self->timer > 6.25f) {
                Moby **dealt;

                SetArabMode(3);
                Lvl05CardGameController_DealCards__Fv();
                dealt = Lvl05CardGameController_GetCards__Fv();
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(dealt[0], 12);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(dealt[1], 3);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(dealt[2], 7);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(dealt[3], 1);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(dealt[4], 2);
                self->phase = 3;
            }
        } else if (self->phase == 3) {
            if (self->timer > 8.03f) {
                int i;

                for (i = 0; i < 5; i++) {
                    HighStakesCard_FlipCard__FP4Moby(cards[i]);
                }
                Lvl05CardGameController_Look__F10l5cgc_look(2);
                self->phase = 4;
            }
        } else if (self->phase == 4) {
            if (self->timer >= 10.0f) {
                if (Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                        controller, D_L15_00296CF8, g_hss_input_sequences, 0)) {
                    self->phase = 5;
                }
            }
        } else {
            if (IsControllerReady(controller).value) {
                self->timer = 0.0f;
                self->phase = 0;
                self->mode = 2;
            }
        }
        break;

    case 2:
        finished = controller->mode == 5;
        CAMDRIVER_EnableControl__Fb(0);
        CAMDRIVER_SetCollision__FbN20(0, 0, 0);
        if (finished) {
            result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);
            if (result != 2) {
                self->mode = result == 0 ? 3 : 4;
                self->timer = 0.0f;
                self->phase = 0;
            }
            break;
        }

        if (self->phase == 0) {
            if (self->timer >= 0.4f) {
                Lvl05CardGameController_Look__F10l5cgc_look(0);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (self->timer >= 4.0f) {
                Lvl05CardGameController_Look__F10l5cgc_look(4);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (self->timer >= 7.6f) {
                Lvl05CardGameController_Look__F10l5cgc_look(2);
                self->phase = 3;
            }
        }

        if (self->phase == 3) {
            SetSexyBotMode(2);
            self->phase = 4;
        } else if (self->phase == 4) {
            if (self->timer > 20.5f) {
                HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[2], 11, cards[6]);
                HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[4], 9, cards[8]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[6], 3, cards[11]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[8], 6, cards[12]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[11], 9, cards[18]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[12], 7, cards[2]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[18], 4, cards[4]);
                SetSexyBotMode(3);
                self->phase = 5;
            }
        } else if (self->phase == 5) {
            if (self->timer > 24.5f) {
                SetSexyBotMode(2);
                Lvl05CardGameController_Look__F10l5cgc_look(0);
                self->phase = 6;
            }
        } else if (self->phase == 6) {
            if (self->timer > 28.0f) {
                SetArabMode(1);
                self->phase = 7;
            }
        } else if (self->phase == 7) {
            if (self->timer > 34.5f) {
                state->playerSucceeding = TimedButtonController_IsPlayerSucceeding__FP4Moby(controller);
                TimedButtonController_ResetCounts__FP4Moby(controller);
                if (!state->playerSucceeding) {
                    HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[1], 14, cards[15]);
                } else {
                    HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[1], 2, cards[15]);
                }
                HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[3], 7, cards[17]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[7], 17, cards[1]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[9], 1, cards[3]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[13], 13, cards[7]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[15], 4, cards[9]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[17], 8, cards[13]);
                SetArabMode(2);
                self->phase = 8;
            }
        } else if (self->phase == 8) {
            if (self->timer > 36.5f) {
                if (!state->playerSucceeding) {
                    SetArabMode(10);
                } else {
                    SetArabMode(9);
                }
                self->phase = 9;
            }
        } else if (self->phase == 9) {
            if (self->timer > 38.0f) {
                Lvl05CardGameController_SwitchToWideCam__Fv();
                if (!state->playerSucceeding) {
                    drop = Lvl05CardGameController_GetArabDrop__Fv();
                } else {
                    drop = Lvl05CardGameController_GetClankDrop__Fv();
                }
                state->bomb = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x605E5133, 0x605E5133, drop, 0);
                self->phase = 10;
            }
        } else if (self->phase == 10) {
            if (self->timer > 38.5f) {
                CardGameBomb_Explode__FP4Moby(state->bomb);
                if (!state->playerSucceeding) {
                    SetArabMode(4);
                    HUDHELP_ForgetHelpWasShown__Fi(-0x14D);
                    SHOW_HELP(D_L15_002937F8, -0x14D, 0xF);
                } else {
                    PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(
                        player, player->maxHealth * D_L15_00296D10 * 0.5f, 0, 1, &self->pos, 0, self, 0);
                    dead = IsActivePlayerDead();
                    if (dead) {
                        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 10, 0.125f, 0, 1, 0.0f);
                        self->phase = 0xF3;
                    } else {
                        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x75, 0.125f, 0, 1, 0.0f);
                    }
                }
                state->bomb = 0;
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[1], 16);
                self->phase = 11;
            }
        } else if (self->phase == 11) {
            if (self->timer > 40.0f) {
                Lvl05CardGameController_SwitchToTableCam__Fv();
                self->phase = 12;
            }
        } else if (self->phase == 12) {
            if (self->timer > 41.0f) {
                Lvl05CardGameController_Look__F10l5cgc_look(4);
                self->phase = 13;
            }
        } else if (self->phase == 13) {
            if (self->timer > 44.0f) {
                SetRussianMode(1);
                self->phase = 14;
            }
        } else if (self->phase == 14) {
            if (self->timer > 50.5f) {
                HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[0], 8, cards[10]);
                HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[2], 17, cards[19]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[5], 16, cards[16]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[10], 6, cards[2]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[14], 11, cards[0]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[16], 17, cards[5]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[19], 6, cards[14]);
                SetRussianMode(2);
                self->phase = 15;
            }
        }
        break;

    case 3:
        if (self->phase == 0) {
            HUDHELP_ForgetHelpWasShown__Fi(-0x144);
            SHOW_HELP(D_L15_00293800, -0x144, 0xFFFFFFFF);
            HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[16], 2);
            SetRussianMode(10);
            self->phase = 1;
        } else if (self->phase == 1) {
            if (self->timer >= 1.4f) {
                Lvl05CardGameController_SwitchToWideCam__Fv();
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (self->timer >= 2.2f) {
                drop = Lvl05CardGameController_GetRussianDrop__Fv();
                state->bomb = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x605E5133, 0x605E5133, drop, 0);
                self->phase = 3;
            }
        } else if (self->phase == 3) {
            if (self->timer >= 2.7f) {
                CardGameBomb_Explode__FP4Moby(state->bomb);
                SetRussianMode(4);
                HUDHELP_ForgetHelpWasShown__Fi(-0x146);
                SHOW_HELP(D_L15_00293810, -0x146, 0xFFFFFFFF);
                self->phase = 4;
            }
        } else if (self->phase == 4) {
            if (self->timer >= 4.5f) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x15D);
                SHOW_HELP(D_L15_00293818, -0x15D, 0xFFFFFFFF);
                self->phase = 5;
            }
        } else if (self->timer >= 8.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;

    case 4:
        if (self->phase == 0) {
            HUDHELP_ForgetHelpWasShown__Fi(-0x144);
            SHOW_HELP(D_L15_00293800, -0x144, 0xFFFFFFFF);
            HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[0], 2);
            self->phase = 1;
        } else if (self->phase == 1) {
            if (self->timer >= 1.4f) {
                Lvl05CardGameController_SwitchToWideCam__Fv();
                self->phase = 2;
            }
        }

        if (self->phase == 2) {
            if (self->timer >= 2.1f) {
                drop = Lvl05CardGameController_GetClankDrop__Fv();
                state->bomb = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x605E5133, 0x605E5133, drop, 0);
                self->phase = 3;
            }
        } else if (self->phase == 3) {
            if (self->timer >= 2.75f) {
                CardGameBomb_Explode__FP4Moby(state->bomb);
                state->bomb = 0;
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[0], 8);
                SetRussianMode(1);
                PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(
                    player, player->maxHealth * D_L15_00296D10 * 0.5f, 0, 1, &self->pos, 0, self, 0);
                dead = IsActivePlayerDead();
                if (dead) {
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 10, 0.125f, 0, 1, 0.0f);
                } else {
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x75, 0.125f, 0, 1, 0.0f);
                }
                self->phase = 4;
            }
        } else {
            dead = IsActivePlayerDead();
            if (!dead) {
                if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x71, 0.125f, 0, 1, 0.0f);
                }
                if (self->timer >= 8.0f) {
                    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                }
            }
        }
        break;
    }
}
