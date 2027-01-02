/* CardGadgetBotEvent_Update__FP4Mobyf -- 3244 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the first gadget bot event of the card game: starts the button sequence
 * and turns the camera, puts four gadget bots on the table and brings in the
 * cards, the first five with their face shown and the others with their back,
 * and shows a warning. While the sequence runs the cards change hands, the
 * Russian is set on fire, a bomb goes off at the player, the Arab is frozen, a
 * weight falls on the sexy bot, which sinks and later comes up again, a laser
 * shot is fired and two missiles are launched. After a success or a failure the
 * bots leave and the event ends. A failure also blows up a missile that is
 * still there, sets the player on fire and hurts him; the event does not end
 * while he is dead.
 *
 * As in the retail code, the center card is fetched at the start of each update
 * and not used.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

/* The rows by name, or the sixteen elements. */
typedef struct MATRIX4 {
    union {
        struct {
            VEC4 right;                         /* 0x00 */
            VEC4 up;                            /* 0x10 */
            VEC4 forward;                       /* 0x20 */
            VEC4 pos;                           /* 0x30 */
        } rows;
        float m[4][4];
    } u;
} MATRIX4;

typedef struct EventParams {
    Moby *controller;                           /* 0x00 */
    Moby *trigger;                              /* 0x04 */
    const MATRIX4 *botPlace;                    /* 0x08 */
} EventParams;

typedef struct EventState {
    Moby *bots[4];                              /* 0x00 */
    Moby *missile;                              /* 0x10 */
    Moby *bomb;                                 /* 0x14 */
    Moby *weight;                               /* 0x18 */
    float height;                               /* 0x1C, where the sexy bot stands */
} EventState;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                                   /* 0x30 */
    char pad_40[0x45 - 0x40];
    unsigned char mode;                         /* 0x45 */
    unsigned char phase;                        /* 0x46 */
    char pad_47[0x54 - 0x47];
    EventParams *params;                        /* 0x54 */
    EventState *state;                          /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    int flags;                                  /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                                /* 0x70 */
};

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                                 /* 0x260 */
    int flags;                                  /* 0x264 */
    char pad_268[0x274 - 0x268];
    float hitPoints;                            /* 0x274 */
    float maxHitPoints;                         /* 0x278 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;
} ActivePlayer;

typedef struct TimedButtonControllerSectionInfo TimedButtonControllerSectionInfo;
typedef struct SectionInput SectionInput;
typedef MATRIX4 *(*CameraUpdate)(float *, float *, int, void *);
extern ActivePlayer g_pActivePlayer;
extern unsigned char G_highStakes_SkipFowardToArena1;
extern const TimedButtonControllerSectionInfo D_L15_00296DF8[];
extern const SectionInput D_L15_00296A58[];
extern const VEC3 D_L15_00296DD0[3];
extern const VEC3 D_L15_00293978;
extern const VEC3 D_L15_00293988;
extern const float D_L15_00296E10;
extern const char D_L15_00293968[];
extern Moby **Lvl05CardGameController_GetCards__Fv(void);
extern Moby *Lvl05CardGameController_GetCenterCard__Fv(void);
extern int Lvl05CardGameController_CanActivate__FP4MobyT0(Moby *controller, Moby *trigger);
extern unsigned char Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *controller, const TimedButtonControllerSectionInfo *sections, const SectionInput *inputs, unsigned char count);
extern void Lvl05CardGameController_SwitchToWideCam__Fv(void);
extern void Lvl05CardGameController_Freeze__FP4Moby(Moby *target);
extern void Lvl05CardGameController_Laser__FP4VEC3T0(VEC3 *from, VEC3 *to);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern void CardGadgetBotEvent_SetCameraTarget__FP4Moby(Moby *self);
extern void CardGadgetBotEvent_UpdatePlayers__Fv(void);
extern void Lvl05CardGameController_Flame__FP4Moby(Moby *target);
extern const MATRIX4 *Lvl05CardGameController_GetClankDrop__Fv(void);
extern const MATRIX4 *Lvl05CardGameController_GetSexyBotDrop__Fv(void);
extern void CardGameMissile_Explode__FP4Moby(Moby *missile);
extern void CardGameBomb_Explode__FP4Moby(Moby *bomb);
extern void CardGameWeight_PlayImpactSound__FP4Moby(Moby *weight);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int duration, int a, int b);
extern void VEC_rotateMatrix4AroundXNoTranslate__FP7MATRIX4f(MATRIX4 *m, float angle);
extern void HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(Moby *self, int card, Moby *target);
extern void HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(Moby *self, int card, Moby *target);
extern Moby *ArabRussian_ArabGetInstance__Fv(void);
extern Moby *ArabRussian_RussianGetInstance__Fv(void);
extern Moby *SexyBot_GetInstance__Fv(void);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int giveXp, int spawnBolts, int countDeath);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, unsigned char flags);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, unsigned char restart, unsigned char loop, float start);
extern MATRIX4 *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, CameraUpdate update, void *arg);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int priority, float time, int blend);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int priority, float time, int blend);
extern void CAMDRIVER_EnableControl__Fb(unsigned char enable);
extern void CAMDRIVER_SetCollision__FbN20(unsigned char a, unsigned char b, unsigned char c);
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

static __inline__ void SetBotMode(EventState *state, int bot, int mode)
{
    state->bots[bot]->mode = mode;
    state->bots[bot]->phase = 0;
}

/* Sends a gadget bot away when its action is over. */
static __inline__ void DismissBot(EventState *state, int bot)
{
    if (state->bots[bot]->phase == 3)
        SetBotMode(state, bot, 4);
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

void CardGadgetBotEvent_Update__FP4Mobyf(Moby *self, float dt)
{
/* Shows a help message under the given help id. */
#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

    PLAYER *player = g_pActivePlayer.player;
    EventParams *params = self->params;
    EventState *state = self->state;
    Moby *controller = params->controller;
    Moby **cards;

    cards = Lvl05CardGameController_GetCards__Fv();
    Lvl05CardGameController_GetCenterCard__Fv();

    if (G_highStakes_SkipFowardToArena1
        && Lvl05CardGameController_CanActivate__FP4MobyT0(controller, params->trigger)) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    self->timer += 1.0f / 25.0f;

    switch (self->mode) {
    case 0:
        if (self->phase == 0) {
            if (Lvl05CardGameController_CanActivate__FP4MobyT0(controller, params->trigger)) {
                if (Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(controller, D_L15_00296DF8, D_L15_00296A58, 3)) {
                    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                    player->moby->flags &= ~0x20;
                    player->flags &= ~0x400;
                    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(3.5f, 100, 1.0f, 3);
                    CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(0.0f, 100, 1.0f, 3);
                    self->phase = 1;
                }
            }
        } else if (self->phase == 1) {
            if (IsRunning(controller).value) {
                int i;

                state->bots[0] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD2F32E52, 0xD2F32E52, params->botPlace, 0);
                state->bots[1] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD2F32E52, 0xD2F32E52, params->botPlace, 5);
                state->bots[2] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD2F32E52, 0xD2F32E52, params->botPlace, 5);
                state->bots[3] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD2F32E52, 0xD2F32E52, params->botPlace, 5);
                AddTo((VEC3 *)&state->bots[1]->pos, &D_L15_00296DD0[0]);
                AddTo((VEC3 *)&state->bots[2]->pos, &D_L15_00296DD0[1]);
                AddTo((VEC3 *)&state->bots[3]->pos, &D_L15_00296DD0[2]);
                for (i = 0; i < 5; i++)
                    cards[i]->mode = 9;
                for (; i < 20; i++)
                    cards[i]->mode = 1;
                self->mode = 2;
                HUDHELP_ForgetHelpWasShown__Fi(-310);
                SHOW_HELP(D_L15_00293968, -310);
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

            Lvl05CardGameController_SwitchToWideCam__Fv();
            if (result != 2) {
                self->mode = result == 0 ? 3 : 4;
                self->timer = 0.0f;
                self->phase = 0;
            }
            break;
        }
        CardGadgetBotEvent_SetCameraTarget__FP4Moby(self);
        CardGadgetBotEvent_UpdatePlayers__Fv();
        if (self->phase == 0) {
            if (self->timer > 3.5f) {
                HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[4], 11, cards[6]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[6], 12, cards[11]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[11], 3, cards[18]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[18], 13, cards[4]);
                Lvl05CardGameController_Flame__FP4Moby(ArabRussian_RussianGetInstance__Fv());
                SetRussianMode(4);
                state->bomb = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x605E5133, 0x605E5133, Lvl05CardGameController_GetClankDrop__Fv(), 0);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (self->timer > 4.0f) {
                CardGameBomb_Explode__FP4Moby(state->bomb);
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 117, 0.125f, 0, 1, 0.0f);
                state->bomb = 0;
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (self->timer > 4.5f) {
                Lvl05CardGameController_Freeze__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                SetArabMode(4);
                self->phase = 3;
            }
        } else if (self->phase == 3) {
            if (self->timer > 5.5f) {
                state->weight = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x6D7AF826, 0x6D7AF826, Lvl05CardGameController_GetSexyBotDrop__Fv(), 0);
                self->phase = 4;
            }
        } else if (self->phase == 4) {
            if (self->timer > 6.0f) {
                CardGameWeight_PlayImpactSound__FP4Moby(state->weight);
                SetSexyBotMode(4);
                {
                    MATRIX4 place = { { {
                        { -1.0f, 0.0f, 0.0f, 0.0f },
                        { 0.0f, 1.0f, 0.0f, 0.0f },
                        { 0.0f, 0.0f, -1.0f, 0.0f },
                        { 3.5f, 2.0f, 4.0f, 1.0f },
                    } } };

                    state->missile = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xC44A1BE9, 0xC44A1BE9, &place, 0);
                    self->phase = 5;
                }
            }
        } else if (self->phase == 5) {
            SexyBot_GetInstance__Fv()->pos.y -= 0.06f;
            if (self->timer > 7.6f) {
                VEC3 from;
                VEC3 to;

                if (state->missile != 0) {
                    MOBY_DestroyMoby__FP4MobybN21(state->missile, 1, 1, 1);
                    state->missile = 0;
                }
                HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[3], 10, cards[15]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[8], 8, cards[14]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[14], 16, cards[8]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[15], 6, cards[3]);
                from = D_L15_00293978;
                to = D_L15_00293988;
                Lvl05CardGameController_Laser__FP4VEC3T0(&from, &to);
                SetBotMode(state, 1, 1);
                SetBotMode(state, 2, 1);
                self->phase = 6;
            }
        } else if (self->phase == 6) {
            if (self->timer > 8.5f) {
                SetBotMode(state, 0, 0);
                SetBotMode(state, 1, 0);
                SetBotMode(state, 2, 2);
                self->phase = 7;
                SetSexyBotMode(4);
            }
        } else if (self->phase == 7) {
            if (SexyBot_GetInstance__Fv()->pos.y < state->height) {
                if (state->weight != 0)
                    VEC_rotateMatrix4AroundXNoTranslate__FP7MATRIX4f((MATRIX4 *)state->weight, 0.0327249235f);
                SexyBot_GetInstance__Fv()->pos.y += 0.06f;
                if (SexyBot_GetInstance__Fv()->pos.y > state->height)
                    SexyBot_GetInstance__Fv()->pos.y = state->height;
            }
            if (self->timer > 12.35f) {
                MATRIX4 place = { { {
                    { 0.0f, 0.0f, -1.0f, 0.0f },
                    { 0.0f, 1.0f, 0.0f, 0.0f },
                    { 1.0f, 0.0f, 0.0f, 0.0f },
                    { -4.5f, 0.5f, -1.5f, 1.0f },
                } } };

                state->missile = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xC44A1BE9, 0xC44A1BE9, &place, 0);
                SetBotMode(state, 0, 1);
                SetBotMode(state, 3, 1);
                if (state->weight != 0) {
                    MOBY_DestroyMoby__FP4MobybN21(state->weight, 1, 1, 1);
                    state->weight = 0;
                }
                self->phase = 8;
            }
        }
        break;
    }

    case 3:
        if (self->timer > 4.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        } else if (self->phase == 0) {
            SetBotMode(state, 0, 3);
            SetBotMode(state, 1, 3);
            SetBotMode(state, 2, 3);
            SetBotMode(state, 3, 3);
            self->phase = 1;
        } else if (self->phase == 1) {
            DismissBot(state, 0);
            DismissBot(state, 1);
            DismissBot(state, 2);
            DismissBot(state, 3);
        }
        break;

    case 4:
        if (IsPlayerDead())
            break;
        if (self->timer > 4.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            break;
        }
        if (self->phase == 0) {
            if (state->missile != 0)
                CardGameMissile_Explode__FP4Moby(state->missile);
            self->phase = 1;
        }
        if (self->phase == 1) {
            Lvl05CardGameController_Flame__FP4Moby(player->moby);
            SetBotMode(state, 0, 3);
            SetBotMode(state, 1, 3);
            SetBotMode(state, 2, 3);
            SetBotMode(state, 3, 3);
            self->phase = 2;
        } else if (self->phase == 2) {
            PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, player->maxHitPoints * D_L15_00296E10, 0, 1, &self->pos, 0, self, 0);
            if (IsPlayerDead())
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 10, 0.125f, 0, 1, 0.0f);
            else
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 117, 0.125f, 0, 1, 0.0f);
            self->phase = 3;
        } else if (self->phase == 3) {
            DismissBot(state, 0);
            DismissBot(state, 1);
            DismissBot(state, 2);
            DismissBot(state, 3);
        }
        break;
    }
}
