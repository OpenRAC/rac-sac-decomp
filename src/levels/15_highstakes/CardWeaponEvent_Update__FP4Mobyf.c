/* CardWeaponEvent_Update__FP4Mobyf -- 2564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the weapon card event of the high stakes game: it waits for the player to start
 * the button sequence, plays the timed scene around the table, then shows the laser hit
 * for a success or a failure and removes the cards and itself.
 * When the player dies, phase 243 is overwritten by phase 7 at once: the retail code
 * itself does both stores.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct CardWeaponParams {
    Moby *controller;                           /* 0x00 */
    Moby *activator;                            /* 0x04 */
} CardWeaponParams;

typedef struct CardWeaponVars {
    int succeeding;                             /* 0x00 */
} CardWeaponVars;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                                   /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode;                         /* 0x45 */
    unsigned char phase;                        /* 0x46 */
    char pad_47[0x54 - 0x47];
    CardWeaponParams *params;                   /* 0x54 */
    CardWeaponVars *vars;                       /* 0x58 */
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

extern PLAYER *g_pActivePlayer;
extern unsigned char G_highStakes_SkipFowardToArena1;
extern char D_L15_00296FB8[];
extern char D_L15_00296A48[];
extern float D_L15_00296FD0;
extern const char D_L15_00294000[];
extern const VEC3 D_L15_00294008;
extern const VEC3 D_L15_00294018;
extern const VEC3 D_L15_00294028;

extern Moby **Lvl05CardGameController_GetCards__Fv(void);
extern Moby *Lvl05CardGameController_GetCenterCard__Fv(void);
extern int Lvl05CardGameController_CanActivate__FP4MobyT0(Moby *controller, Moby *activator);
extern int Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *controller, const void *info, const void *inputs, unsigned char count);
extern void Lvl05CardGameController_SwitchToTableCam__Fv(void);
extern void Lvl05CardGameController_SwitchToWideCam__Fv(void);
extern void Lvl05CardGameController_Look__F10l5cgc_look(int look);
extern void Lvl05CardGameController_ShowCenterCard__Fv(void);
extern void Lvl05CardGameController_Freeze__FP4Moby(Moby *moby);
extern void Lvl05CardGameController_Laser__FP4VEC3T0(VEC3 *from, VEC3 *to);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern int TimedButtonController_IsPlayerSucceeding__FP4Moby(Moby *controller);
extern void TimedButtonController_ResetCounts__FP4Moby(Moby *controller);
extern void HighStakesCard_Hide__FP4Moby(Moby *card);
extern void HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(Moby *card, int type);
extern Moby *ArabRussian_ArabGetInstance__Fv(void);
extern Moby *ArabRussian_RussianGetInstance__Fv(void);
extern Moby *SexyBot_GetInstance__Fv(void);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(PLAYER *player, float amount, int type, int strength, const void *pos, void *param, Moby *moby, int flag);

static __inline__ void SetMode(Moby *moby, int mode)
{
    moby->mode = mode;
}

#define SET_STATE(moby, state) (SetMode(moby, state), (moby)->phase = 0)

static __inline__ void SetArabState(int state)
{
    ArabRussian_ArabGetInstance__Fv()->mode = state;
    ArabRussian_ArabGetInstance__Fv()->phase = 0;
}

static __inline__ unsigned char IsPlayerDead(void)
{
    return g_pActivePlayer->hitPoints <= 0.0f;
}

/* A C++ bool result, one byte wide. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ int IsActive(const Moby *moby)
{
    return moby->flags & 1;
}

static __inline__ Bool IsControllerRunning(Moby *controller)
{
    Bool result;

    result.value = IsActive(controller) && controller->mode >= 2;
    return result;
}

void CardWeaponEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    CardWeaponParams *params = self->params;
    CardWeaponVars *vars = self->vars;
    Moby *controller = params->controller;
    Moby **cards;
    Moby *center;

    self->timer += dt;
    cards = Lvl05CardGameController_GetCards__Fv();
    center = Lvl05CardGameController_GetCenterCard__Fv();

    if (G_highStakes_SkipFowardToArena1
        && Lvl05CardGameController_CanActivate__FP4MobyT0(controller, params->activator)) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    switch (self->mode) {
    case 0:
        if (self->phase == 0) {
            if (Lvl05CardGameController_CanActivate__FP4MobyT0(controller, params->activator)
                && Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(controller, D_L15_00296FB8, D_L15_00296A48, 1))
                self->phase = 1;
        } else {
            if (IsControllerRunning(controller).value) {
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
            SetArabState(1);
            self->phase = 1;
        } else if (self->phase == 1) {
            if (self->timer > 10.5f) {
                HighStakesCard_Hide__FP4Moby(cards[4]);
                HighStakesCard_Hide__FP4Moby(cards[9]);
                HighStakesCard_Hide__FP4Moby(cards[11]);
                HighStakesCard_Hide__FP4Moby(cards[16]);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(center, 1);
                Lvl05CardGameController_ShowCenterCard__Fv();
                SetArabState(2);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (self->timer > 14.5f) {
                SetArabState(1);
                HighStakesCard_Hide__FP4Moby(center);
                Lvl05CardGameController_Look__F10l5cgc_look(4);
                self->phase = 3;
            }
        } else if (self->phase == 3) {
            if (self->timer > 18.0f) {
                SET_STATE(ArabRussian_RussianGetInstance__Fv(), 1);
                self->phase = 4;
            }
        } else if (self->phase == 4) {
            if (self->timer > 24.5f) {
                HighStakesCard_Hide__FP4Moby(cards[0]);
                HighStakesCard_Hide__FP4Moby(cards[8]);
                HighStakesCard_Hide__FP4Moby(cards[10]);
                HighStakesCard_Hide__FP4Moby(cards[19]);
                SET_STATE(ArabRussian_RussianGetInstance__Fv(), 2);
                self->phase = 5;
            }
        } else if (self->phase == 5) {
            if (self->timer > 26.5f) {
                vars->succeeding = TimedButtonController_IsPlayerSucceeding__FP4Moby(controller);
                TimedButtonController_ResetCounts__FP4Moby(controller);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(center, 6);
                Lvl05CardGameController_ShowCenterCard__Fv();
                if (vars->succeeding == 0)
                    SET_STATE(ArabRussian_RussianGetInstance__Fv(), 10);
                else
                    SET_STATE(ArabRussian_RussianGetInstance__Fv(), 9);
                Lvl05CardGameController_SwitchToWideCam__Fv();
                self->phase = 6;
            }
        } else if (self->phase == 6) {
            if (self->timer > 28.0f) {
                if (vars->succeeding == 0) {
                    Lvl05CardGameController_Freeze__FP4Moby(ArabRussian_RussianGetInstance__Fv());
                    SET_STATE(ArabRussian_RussianGetInstance__Fv(), 4);
                    HUDHELP_ForgetHelpWasShown__Fi(-351);
                    HUDHELP_showHelp__FPCciUibT3(D_L15_00294000, -351, 0xFFFFFFFF, 0, 0);
                } else {
                    Lvl05CardGameController_Freeze__FP4Moby(player->moby);
                    PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, player->maxHitPoints * D_L15_00296FD0 * 0.5f, 0, 1, &self->pos, 0, self, 0);
                    if (IsPlayerDead()) {
                        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 10, 0.125f, 0, 1, 0.0f);
                        self->phase = 243;
                    } else {
                        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 117, 0.125f, 0, 1, 0.0f);
                    }
                }
                self->phase = 7;
            }
        } else if (self->phase == 7) {
            if (self->timer > 30.5f) {
                Lvl05CardGameController_SwitchToTableCam__Fv();
                HighStakesCard_Hide__FP4Moby(center);
                self->phase = 8;
            }
        } else if (self->phase == 8) {
            if (self->timer > 31.5f) {
                Lvl05CardGameController_Look__F10l5cgc_look(2);
                self->phase = 9;
            }
        } else if (self->phase == 9) {
            if (self->timer > 34.0f) {
                SET_STATE(SexyBot_GetInstance__Fv(), 2);
                self->phase = 10;
            }
        } else if (self->phase == 10) {
            if (self->timer > 39.0f) {
                HighStakesCard_Hide__FP4Moby(cards[3]);
                HighStakesCard_Hide__FP4Moby(cards[5]);
                HighStakesCard_Hide__FP4Moby(cards[12]);
                HighStakesCard_Hide__FP4Moby(cards[17]);
                self->phase = 11;
            }
        } else if (self->phase == 11) {
            if (self->timer > 41.5f) {
                SET_STATE(SexyBot_GetInstance__Fv(), 3);
                HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(center, 7);
                Lvl05CardGameController_ShowCenterCard__Fv();
                self->phase = 12;
            }
        }
        break;
    }

    case 3:
        if (self->timer > 4.0f) {
            SET_STATE(self, 5);
        } else if (self->phase == 0) {
            if (self->timer >= 2.0f) {
                VEC3 from = D_L15_00294008;
                VEC3 to = D_L15_00294018;

                Lvl05CardGameController_Laser__FP4VEC3T0(&from, &to);
                SET_STATE(ArabRussian_RussianGetInstance__Fv(), 9);
                SetArabState(9);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (self->timer >= 2.3f) {
                SET_STATE(SexyBot_GetInstance__Fv(), 4);
                self->phase = 2;
            }
        }
        break;

    case 4:
        if (!IsPlayerDead()) {
            if (self->timer > 4.0f) {
                SET_STATE(self, 5);
            } else if (self->phase == 0) {
                if (self->timer >= 2.0f) {
                    VEC3 from = D_L15_00294028;
                    VEC3 to = D_L15_00294018;

                    Lvl05CardGameController_Laser__FP4VEC3T0(&from, &to);
                    self->phase = 1;
                }
            } else if (self->timer >= 2.25f) {
                PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, player->maxHitPoints * D_L15_00296FD0 * 0.5f, 0, 1, &self->pos, 0, self, 0);
                if (IsPlayerDead())
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 10, 0.125f, 0, 1, 0.0f);
                else
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 117, 0.125f, 0, 1, 0.0f);
                SET_STATE(SexyBot_GetInstance__Fv(), 1);
                SET_STATE(ArabRussian_RussianGetInstance__Fv(), 9);
                SetArabState(9);
                self->phase = 1;
            }
        }
        break;

    case 5:
        HighStakesCard_Hide__FP4Moby(cards[1]);
        HighStakesCard_Hide__FP4Moby(cards[2]);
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
