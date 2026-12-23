/* CardBombEvent2_Update__FP4Mobyf -- 3456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the second bomb event of the card game: starts the button sequence,
 * plays the scripted card passing, then ends with the bombs falling either on
 * the opponents or on the player, depending on how the sequence went.
 */

typedef struct MATRIX4 MATRIX4;
struct State;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;               /* 0x30 */
    char pad_40[0x5];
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

typedef struct CardBombEventParams {
    Moby *table;            /* 0x0 */
    Moby *trigger;          /* 0x4 */
} CardBombEventParams;

typedef struct CardBombEventState {
    Moby *bombs[3];         /* 0x0 */
    Moby *card;             /* 0xC */
    int succeeded;          /* 0x10 */
} CardBombEventState;

typedef struct StateMachine {
    struct State *current;
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;             /* 0x260 */
    char pad_264[0x10];
    float health;           /* 0x274 */
    float maxHealth;        /* 0x278 */
    char pad_27C[0xAB4 - 0x27C];
    StateMachine states;    /* 0xAB4 */
    char pad_AB8[0xCB8 - 0xAB8];
    char stateCards[4];     /* 0xCB8 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned char G_highStakes_SkipFowardToArena2;
extern float D_L15_00296D60;
extern char D_L15_00296D48[];
extern char D_L15_00296A60[];
extern char D_L15_002938C0[];

extern Moby **Lvl05CardGameController_GetCards__Fv(void);
extern int Lvl05CardGameController_CanActivate__FP4MobyT0(Moby *table, Moby *trigger);
extern void Lvl05CardGameController_SwitchToWideCam__Fv(void);
extern void Lvl05CardGameController_SwitchToTableCam__Fv(void);
extern int Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *table, const void *sections, const void *inputs, int count);
extern void Lvl05CardGameController_Look__F10l5cgc_look(int look);
extern const MATRIX4 *Lvl05CardGameController_GetArabDrop__Fv(void);
extern const MATRIX4 *Lvl05CardGameController_GetClankDrop__Fv(void);
extern const MATRIX4 *Lvl05CardGameController_GetRussianDrop__Fv(void);
extern const MATRIX4 *Lvl05CardGameController_GetSexyBotDrop__Fv(void);
extern void TimedButtonController_ReOffset__Fv(void);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *table);
extern int TimedButtonController_IsPlayerSucceeding__FP4Moby(Moby *table);
extern void TimedButtonController_ResetCounts__FP4Moby(Moby *table);
extern Moby *SexyBot_GetInstance__Fv(void);
extern Moby *ArabRussian_ArabGetInstance__Fv(void);
extern Moby *ArabRussian_RussianGetInstance__Fv(void);
extern void HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(Moby *card, int type, Moby *target);
extern void HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(Moby *card, int type, Moby *target);
extern void HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(Moby *card, int type);
extern void CardGameBomb_Explode__FP4Moby(Moby *bomb);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int n);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern int PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(PLAYER *player, float amount, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *source, int flag);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

/* Shows a help text even when the player has already seen it. */
#define SHOW_HELP_AGAIN(text, id) \
    do { \
        HUDHELP_ForgetHelpWasShown__Fi(id); \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

static __inline__ unsigned char IsPlayerDead(void)
{
    return g_pActivePlayer->health <= 0.0f;
}

/* A C++ bool result: a single byte. */
typedef struct Bool {
    unsigned char value;    /* 0x0 */
} Bool;

static __inline__ Bool IsTableReady(Moby *table)
{
    Bool ready;

    ready.value = 0;
    if ((table->flags & 1) && table->mode >= 2)
        ready.value = 1;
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

void CardBombEvent2_Update__FP4Mobyf(Moby *self, float dt)
{
    CardBombEventParams *params = (CardBombEventParams *)self->params;
    CardBombEventState *state = (CardBombEventState *)self->state;
    Moby *table = params->table;
    PLAYER *player = g_pActivePlayer;
    Moby **cards = Lvl05CardGameController_GetCards__Fv();
    const MATRIX4 *drop;
    unsigned char finished;
    int result;

    self->timer += dt;
    if (G_highStakes_SkipFowardToArena2 && Lvl05CardGameController_CanActivate__FP4MobyT0(table, params->trigger)) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    switch (self->mode) {
    case 0:
        if (self->phase == 0) {
            if (Lvl05CardGameController_CanActivate__FP4MobyT0(table, params->trigger)) {
                self->phase = 1;
                SetActiveState__12StateMachineP5State(&player->states, (struct State *)player->stateCards);
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x71, 0.125f, 0, 1, 0.0f);
            }
        } else {
            Lvl05CardGameController_SwitchToWideCam__Fv();
            self->phase = 0;
            self->mode = 1;
            self->timer = 0.0f;
        }
        break;

    case 1:
        if (self->phase == 0) {
            if (self->timer >= 0.0f) {
                TimedButtonController_ReOffset__Fv();
                if (Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(table, D_L15_00296D48, D_L15_00296A60, 4)) {
                    self->phase = 1;
                }
            }
        } else {
            if (IsTableReady(table).value) {
                Lvl05CardGameController_SwitchToTableCam__Fv();
                self->phase = 0;
                self->mode = 2;
                self->timer = 0.0f;
            }
        }
        break;

    case 2:
        finished = table->mode == 5;
        CAMDRIVER_EnableControl__Fb(0);
        CAMDRIVER_SetCollision__FbN20(0, 0, 0);
        if (finished) {
            result = TimedButtonController_DidPlayerSucceed__FP4Moby(table);
            if (result != 2) {
                if (result == 0) {
                    self->mode = 3;
                } else {
                    self->mode = 4;
                }
                self->timer = 0.0f;
                self->phase = 0;
            }
            break;
        }
        if (self->phase == 0) {
            SetSexyBotMode(2);
            self->phase = 1;
        } else if (self->phase == 1) {
            if (self->timer > 10.5f) {
                HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[2], 2, cards[6]);
                HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[4], 2, cards[8]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[6], 3, cards[11]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[8], 6, cards[12]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[11], 9, cards[15]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[12], 7, cards[18]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[15], 4, cards[2]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[18], 4, cards[4]);
                SetSexyBotMode(3);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (self->timer > 14.5f) {
                SetSexyBotMode(2);
                Lvl05CardGameController_Look__F10l5cgc_look(0);
                self->phase = 3;
            }
        } else if (self->phase == 3) {
            if (self->timer > 18.0f) {
                SetArabMode(1);
                self->phase = 4;
            }
        } else if (self->phase == 4) {
            if (self->timer > 24.5f) {
                state->succeeded = TimedButtonController_IsPlayerSucceeding__FP4Moby(table);
                TimedButtonController_ResetCounts__FP4Moby(table);
                if (state->succeeded == 0) {
                    HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[3], 0xd, cards[9]);
                } else {
                    HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[3], 2, cards[9]);
                }
                HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[1], 2, cards[5]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[5], 2, cards[10]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[9], 1, cards[13]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[10], 2, cards[17]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[13], 0xd, cards[19]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[17], 0xc, cards[1]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[19], 0x11, cards[3]);
                SetArabMode(2);
                self->phase = 5;
            }
        } else if (self->phase == 5) {
            if (self->timer > 26.5f) {
                if (state->succeeded == 0) {
                    ArabRussian_ArabGetInstance__Fv()->mode = 0xA;
                } else {
                    ArabRussian_ArabGetInstance__Fv()->mode = 9;
                }
                ArabRussian_ArabGetInstance__Fv()->phase = 0;
                self->phase = 6;
            }
        } else if (self->phase == 6) {
            if (self->timer > 28.0f) {
                Lvl05CardGameController_SwitchToWideCam__Fv();
                if (state->succeeded == 0) {
                    drop = Lvl05CardGameController_GetArabDrop__Fv();
                } else {
                    drop = Lvl05CardGameController_GetClankDrop__Fv();
                }
                state->bombs[0] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x605E5133, 0x605E5133, drop, 0);
                self->phase = 7;
            }
        } else if (self->phase == 7) {
            if (self->timer > 28.5f) {
                CardGameBomb_Explode__FP4Moby(state->bombs[0]);
                state->bombs[0] = 0;
                if (state->succeeded == 0) {
                    SetArabMode(4);
                } else {
                    PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, player->maxHealth * D_L15_00296D60 * 0.5f, 0, 1, &self->pos, 0, self, 0);
                    if (IsPlayerDead()) {
                        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0xA, 0.125f, 0, 1, 0.0f);
                        self->phase = 0xF3;
                    } else {
                        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x75, 0.125f, 0, 1, 0.0f);
                    }
                }
                self->phase = 8;
            }
        } else if (self->phase == 8) {
            if (self->timer > 30.0f) {
                Lvl05CardGameController_SwitchToTableCam__Fv();
                self->phase = 9;
            }
        } else if (self->phase == 9) {
            if (self->timer > 32.0f) {
                Lvl05CardGameController_Look__F10l5cgc_look(4);
                self->phase = 10;
            }
        } else if (self->phase == 10) {
            if (self->timer > 34.0f) {
                SetRussianMode(1);
                self->phase = 11;
            }
        } else if (self->phase == 11) {
            if (self->timer > 40.5f) {
                HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[0], 8, cards[10]);
                HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[3], 2, cards[14]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[5], 0x10, cards[16]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[7], 0x11, cards[19]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[10], 6, cards[0]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[14], 0xb, cards[3]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[16], 0x11, cards[5]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[19], 3, cards[7]);
                SetRussianMode(2);
                self->phase = 12;
            }
        }
        break;

    case 3:
        if (self->phase == 0) {
            HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[0], 2);
            self->phase = 1;
        } else if (self->phase == 1) {
            if (self->timer >= 1.4f) {
                Lvl05CardGameController_SwitchToWideCam__Fv();
                SetRussianMode(1);
                state->bombs[0] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x605E5133, 0x605E5133, Lvl05CardGameController_GetRussianDrop__Fv(), 0);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (self->timer >= 1.5f) {
                state->bombs[1] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x605E5133, 0x605E5133, Lvl05CardGameController_GetSexyBotDrop__Fv(), 0);
                self->phase = 3;
            }
        } else if (self->phase == 3) {
            if (self->timer >= 1.6f) {
                state->bombs[2] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x605E5133, 0x605E5133, Lvl05CardGameController_GetArabDrop__Fv(), 0);
                self->phase = 4;
            }
        } else if (self->phase == 4) {
            if (self->timer >= 1.9f) {
                CardGameBomb_Explode__FP4Moby(state->bombs[0]);
                state->bombs[0] = 0;
                SetRussianMode(4);
                self->phase = 5;
            }
        } else if (self->phase == 5) {
            if (self->timer >= 2.0f) {
                CardGameBomb_Explode__FP4Moby(state->bombs[1]);
                state->bombs[1] = 0;
                SetSexyBotMode(4);
                self->phase = 6;
            }
        } else if (self->phase == 6) {
            if (self->timer >= 2.1f) {
                CardGameBomb_Explode__FP4Moby(state->bombs[2]);
                state->bombs[2] = 0;
                SetArabMode(4);
                self->phase = 7;
            }
        } else if (self->phase == 7) {
            if (self->timer >= 2.5f) {
                SHOW_HELP_AGAIN(D_L15_002938C0, -0x160);
                self->phase = 8;
            }
        } else {
            if (self->timer >= 4.0f) {
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[0], 0x11);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[1], 0xB);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[2], 6);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[3], 1);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[4], 3);
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
        break;

    case 4:
        if (self->phase == 0) {
            HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[0], 0xA);
            self->phase = 1;
        } else if (self->phase == 1) {
            if (self->timer >= 1.5f) {
                Lvl05CardGameController_SwitchToWideCam__Fv();
                state->card = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x16CA9663, 0x16CA9663, Lvl05CardGameController_GetClankDrop__Fv(), 0);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (self->timer >= 2.5f) {
                state->bombs[0] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x605E5133, 0x605E5133, Lvl05CardGameController_GetClankDrop__Fv(), 0);
                self->phase = 3;
            }
        } else if (self->phase == 3) {
            if (self->timer >= 3.0f) {
                CardGameBomb_Explode__FP4Moby(state->bombs[0]);
                state->bombs[0] = 0;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x75, 0.125f, 0, 1, 0.0f);
                PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, player->maxHealth * D_L15_00296D60 * 0.5f, 0, 1, &self->pos, 0, self, 0);
                self->phase = 4;
            }
        } else if (self->phase == 4) {
            if (self->timer >= 3.1f) {
                MOBY_DestroyMoby__FP4MobybN21(state->card, 0, 1, 1);
                state->card = 0;
                self->phase = 5;
            }
        } else if (!IsPlayerDead()) {
            if (self->timer >= 4.0f) {
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[0], 0x11);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[1], 0xB);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[2], 6);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[3], 1);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(cards[4], 3);
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
        break;
    }
}
