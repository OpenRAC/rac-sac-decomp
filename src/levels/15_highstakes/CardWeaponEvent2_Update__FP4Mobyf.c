/* CardWeaponEvent2_Update__FP4Mobyf -- 2544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the second weapon event of the card game: starts the button sequence,
 * plays the timed scene where the cards are turned and the weapon hits the
 * player or the Russian, then the scenes for success and failure.
 * When the player dies, phase 243 is overwritten by phase 8 at once: the retail code
 * itself does both stores.
 */

typedef struct Moby Moby;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct EventParams {
    Moby *controller;                           /* 0x00 */
    Moby *trigger;                              /* 0x04 */
} EventParams;

typedef struct EventVars {
    Moby *weight;                               /* 0x00 */
    int succeeding;                             /* 0x04 */
} EventVars;

struct Moby {
    float scaleX;                               /* 0x00 */
    char pad_04[0x14 - 0x04];
    float scaleY;                               /* 0x14 */
    char pad_18[0x30 - 0x18];
    VEC4 pos;                                   /* 0x30 */
    char pad_40[0x45 - 0x40];
    unsigned char mode;                         /* 0x45 */
    unsigned char phase;                        /* 0x46 */
    char pad_47[0x54 - 0x47];
    EventParams *params;                        /* 0x54 */
    EventVars *vars;                            /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;                         /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                                /* 0x70 */
};

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                                 /* 0x260 */
    char pad_264[0x274 - 0x264];
    float hitPoints;                            /* 0x274 */
    float maxHitPoints;                         /* 0x278 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern unsigned char G_highStakes_SkipFowardToArena2;
extern char D_L15_00296FF0[];
extern char D_L15_00296A68[];
extern float D_L15_00297008;

extern Moby **Lvl05CardGameController_GetCards__Fv(void);
extern Moby *Lvl05CardGameController_GetCenterCard__Fv(void);
extern int Lvl05CardGameController_CanActivate__FP4MobyT0(Moby *controller, Moby *trigger);
extern int Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *controller, const void *sections, const void *inputs, int count);
extern void Lvl05CardGameController_SwitchToTableCam__Fv(void);
extern void Lvl05CardGameController_SwitchToWideCam__Fv(void);
extern void Lvl05CardGameController_ShowCenterCard__Fv(void);
extern void Lvl05CardGameController_Look__F10l5cgc_look(int look);
extern const MATRIX4 *Lvl05CardGameController_GetRussianDrop__Fv(void);
extern void Lvl05CardGameController_Flame__FP4Moby(Moby *target);
extern void Lvl05CardGameController_Freeze__FP4Moby(Moby *target);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern int TimedButtonController_IsPlayerSucceeding__FP4Moby(Moby *controller);
extern void TimedButtonController_ResetCounts__FP4Moby(Moby *controller);
extern void HighStakesCard_Hide__FP4Moby(Moby *card);
extern void HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(Moby *card, int type);
extern void CardGameWeight_PlayImpactSound__FP4Moby(Moby *weight);
extern Moby *ArabRussian_ArabGetInstance__Fv(void);
extern Moby *ArabRussian_RussianGetInstance__Fv(void);
extern Moby *SexyBot_GetInstance__Fv(void);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned type, unsigned id, const MATRIX4 *m, int n);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern int PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(PLAYER *player, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *moby, int flag);

static __inline__ unsigned char IsPlayerDead(void)
{
    return g_pActivePlayer.player->hitPoints <= 0.0f;
}

/* A C++ bool result, one byte wide. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ int IsActive(const Moby *moby)
{
    return moby->flags & 1;
}

static __inline__ Bool IsRunning(Moby *controller)
{
    Bool result;

    result.value = IsActive(controller) && controller->mode >= 2;
    return result;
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

void CardWeaponEvent2_Update__FP4Mobyf(Moby *self, float dt)
{
    EventParams *params = self->params;
    EventVars *vars = self->vars;
    Moby *controller = params->controller;
    PLAYER *player;
    Moby **cards;
    Moby *center;

    self->timer += dt;
    player = g_pActivePlayer.player;
    cards = Lvl05CardGameController_GetCards__Fv();
    center = Lvl05CardGameController_GetCenterCard__Fv();

    if (G_highStakes_SkipFowardToArena2
        && Lvl05CardGameController_CanActivate__FP4MobyT0(controller, params->trigger)) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    switch (self->mode) {
    case 0:
        if (self->phase == 0) {
            if (Lvl05CardGameController_CanActivate__FP4MobyT0(controller, params->trigger)) {
                if (Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(controller, D_L15_00296FF0, D_L15_00296A68, 5))
                    self->phase = 1;
            }
        } else {
            if (IsRunning(controller).value) {
                Lvl05CardGameController_SwitchToTableCam__Fv();
                self->mode = 2;
                self->phase = 0;
                self->timer = 0.0f;
            }
        }
        break;

    case 2: {
        int finished = controller->mode == 5;

        CAMDRIVER_EnableControl__Fb(0);
        CAMDRIVER_SetCollision__FbN20(0, 0, 0);
        if (finished) {
            int result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);

            if (result != 2) {
                Lvl05CardGameController_SwitchToWideCam__Fv();
                self->mode = result == 0 ? 3 : 4;
                self->timer = 0.0f;
                self->phase = 0;
            }
        } else if (self->phase == 0) {
            Lvl05CardGameController_Look__F10l5cgc_look(0);
            SetArabMode(1);
            self->phase = 1;
        } else if (self->phase == 1) {
            if (self->timer > 10.5f) {
                HighStakesCard_Hide__FP4Moby(cards[4]);
                HighStakesCard_Hide__FP4Moby(cards[9]);
                HighStakesCard_Hide__FP4Moby(cards[11]);
                HighStakesCard_Hide__FP4Moby(cards[16]);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(center, 4);
                Lvl05CardGameController_ShowCenterCard__Fv();
                SetArabMode(2);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (self->timer > 14.5f) {
                SetArabMode(1);
                HighStakesCard_Hide__FP4Moby(center);
                Lvl05CardGameController_Look__F10l5cgc_look(4);
                self->phase = 3;
            }
        } else if (self->phase == 3) {
            if (self->timer > 18.0f) {
                SetRussianMode(1);
                self->phase = 4;
            }
        } else if (self->phase == 4) {
            if (self->timer > 24.5f) {
                HighStakesCard_Hide__FP4Moby(cards[2]);
                HighStakesCard_Hide__FP4Moby(cards[8]);
                HighStakesCard_Hide__FP4Moby(cards[10]);
                HighStakesCard_Hide__FP4Moby(cards[19]);
                SetRussianMode(2);
                self->phase = 5;
            }
        } else if (self->phase == 5) {
            if (self->timer > 26.5f) {
                int mode;

                vars->succeeding = TimedButtonController_IsPlayerSucceeding__FP4Moby(controller);
                TimedButtonController_ResetCounts__FP4Moby(controller);
                Lvl05CardGameController_SwitchToWideCam__Fv();
                Lvl05CardGameController_ShowCenterCard__Fv();
                if (vars->succeeding == 0) {
                    HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(center, 17);
                    mode = 10;
                } else {
                    HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(center, 3);
                    mode = 9;
                }
                SetRussianMode(mode);
                self->phase = 6;
            }
        } else if (self->phase == 6) {
            if (self->timer > 28.0f) {
                if (vars->succeeding == 0)
                    vars->weight = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x6D7AF826, 0x6D7AF826, Lvl05CardGameController_GetRussianDrop__Fv(), 0);
                self->phase = 7;
            }
        } else if (self->phase == 7) {
            if (self->timer > 28.5f) {
                if (vars->succeeding == 0) {
                    CardGameWeight_PlayImpactSound__FP4Moby(vars->weight);
                    SetRussianMode(4);
                } else {
                    Lvl05CardGameController_Flame__FP4Moby(player->moby);
                    PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, player->maxHitPoints * D_L15_00297008 * 0.5f, 0, 1, &self->pos, 0, self, 0);
                    if (IsPlayerDead()) {
                        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 10, 0.125f, 0, 1, 0.0f);
                        self->phase = 243;
                    } else {
                        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 117, 0.125f, 0, 1, 0.0f);
                    }
                }
                HighStakesCard_Hide__FP4Moby(center);
                self->phase = 8;
            }
        } else if (self->phase == 8) {
            if (vars->succeeding == 0 && self->timer <= 28.8f) {
                ArabRussian_RussianGetInstance__Fv()->scaleY -= 0.107f;
                ArabRussian_RussianGetInstance__Fv()->scaleX -= 0.04f;
            }
            if (self->timer > 30.0f) {
                Lvl05CardGameController_SwitchToTableCam__Fv();
                self->phase = 9;
            }
        } else if (self->phase == 9) {
            if (self->timer > 31.5f) {
                Lvl05CardGameController_Look__F10l5cgc_look(2);
                self->phase = 10;
            }
        } else if (self->phase == 10) {
            if (self->timer > 34.0f) {
                SetSexyBotMode(2);
                if (vars->succeeding == 0) {
                    if (vars->weight) {
                        MOBY_DestroyMoby__FP4MobybN21(vars->weight, 1, 1, 1);
                        vars->weight = 0;
                    }
                    ArabRussian_RussianGetInstance__Fv()->scaleY = 1.0f;
                    ArabRussian_RussianGetInstance__Fv()->scaleX = 1.0f;
                }
                self->phase = 11;
            }
        } else if (self->phase == 11) {
            if (self->timer > 39.0f) {
                HighStakesCard_Hide__FP4Moby(cards[3]);
                HighStakesCard_Hide__FP4Moby(cards[5]);
                HighStakesCard_Hide__FP4Moby(cards[12]);
                HighStakesCard_Hide__FP4Moby(cards[17]);
                self->phase = 12;
            }
        } else if (self->phase == 12) {
            if (self->timer > 41.5f) {
                SetSexyBotMode(3);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(center, 6);
                Lvl05CardGameController_ShowCenterCard__Fv();
                self->phase = 13;
            }
        }
        break;
    }

    case 3:
        if (self->phase == 0) {
            Lvl05CardGameController_Freeze__FP4Moby(SexyBot_GetInstance__Fv());
            SetSexyBotMode(4);
            SetRussianMode(9);
            SetArabMode(9);
            HighStakesCard_Hide__FP4Moby(center);
            self->phase = 1;
        } else if (self->timer >= 4.0f) {
            self->phase = 0;
            self->mode = 5;
        }
        break;

    case 4:
        if (IsPlayerDead())
            break;
        if (self->phase == 0) {
            Lvl05CardGameController_Freeze__FP4Moby(player->moby);
            PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, player->maxHitPoints * D_L15_00297008 * 0.5f, 0, 1, &self->pos, 0, self, 0);
            if (IsPlayerDead())
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 10, 0.125f, 0, 1, 0.0f);
            else
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 117, 0.125f, 0, 1, 0.0f);
            SetSexyBotMode(1);
            SetRussianMode(9);
            SetArabMode(9);
            HighStakesCard_Hide__FP4Moby(center);
            self->phase = 1;
        } else if (self->timer >= 4.0f) {
            self->phase = 0;
            self->mode = 5;
        }
        break;

    case 5:
        HighStakesCard_Hide__FP4Moby(cards[0]);
        HighStakesCard_Hide__FP4Moby(cards[1]);
        HighStakesCard_Hide__FP4Moby(cards[6]);
        HighStakesCard_Hide__FP4Moby(cards[7]);
        HighStakesCard_Hide__FP4Moby(cards[13]);
        HighStakesCard_Hide__FP4Moby(cards[14]);
        HighStakesCard_Hide__FP4Moby(cards[15]);
        HighStakesCard_Hide__FP4Moby(cards[18]);
        HighStakesCard_Hide__FP4Moby(center);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        break;
    }
}
