/* CardGadgetBotEvent2_Update__FP4Mobyf -- 3128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the second gadget bot event of the card game: starts the button
 * sequence and turns the camera, puts four gadget bots on the table and brings
 * in the cards, the first five with their face shown and the others with their
 * back. While the sequence runs the cards change hands, the Russian is shocked,
 * the Arab is frozen, a missile explodes at the sexy bot, the Russian is set on
 * fire and then frozen, a laser shot is fired and a second missile is launched.
 * After a success or a failure the bots leave and the event ends with the
 * reward. A failure also blows up the last missile, if one was launched, shocks
 * the player and hurts him; the event does not end while he is dead.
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
typedef struct MobyShockedConfig { char pad_00[0x20]; } MobyShockedConfig;
typedef struct MobyFlameConfig { char pad_00[0x18]; } MobyFlameConfig;
typedef struct MobyFlameEffect { char pad_00[0x20]; } MobyFlameEffect;
typedef MATRIX4 *(*CameraUpdate)(float *, float *, int, void *);
extern ActivePlayer g_pActivePlayer;
extern unsigned char G_highStakes_SkipFowardToArena2;
extern const MobyFlameEffect G_mobyFlameDefaultEffect;
extern const TimedButtonControllerSectionInfo D_L15_00296E98[];
extern const SectionInput D_L15_00296A78[];
extern const VEC3 D_L15_00296E38[3];
extern const MobyShockedConfig D_L15_00296E78;
extern const MobyFlameConfig D_L15_00296E60;
extern const VEC3 D_L15_00293978;
extern const VEC3 D_L15_00293988;
extern const float D_L15_00296EB0;
extern Moby **Lvl05CardGameController_GetCards__Fv(void);
extern Moby *Lvl05CardGameController_GetCenterCard__Fv(void);
extern int Lvl05CardGameController_CanActivate__FP4MobyT0(Moby *controller, Moby *trigger);
extern unsigned char Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *controller, const TimedButtonControllerSectionInfo *sections, const SectionInput *inputs, unsigned char count);
extern void Lvl05CardGameController_SwitchToWideCam__Fv(void);
extern void Lvl05CardGameController_Freeze__FP4Moby(Moby *target);
extern void Lvl05CardGameController_Laser__FP4VEC3T0(VEC3 *from, VEC3 *to);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern void CardGadgetBotEvent2_SetCamera__FP4Moby(Moby *self);
extern void CardGadgetBotEvent2_UpdatePlayers__Fv(void);
extern void CardGadgetBotEvent2_Reward__Fv(void);
extern void CardGameMissile_Explode__FP4Moby(Moby *missile);
extern void HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(Moby *self, int card, Moby *target);
extern void HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(Moby *self, int card, Moby *target);
extern Moby *ArabRussian_ArabGetInstance__Fv(void);
extern Moby *ArabRussian_RussianGetInstance__Fv(void);
extern Moby *SexyBot_GetInstance__Fv(void);
extern void MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(Moby *moby, const MobyShockedConfig *config, float damage, unsigned int flags, PLAYER *player, int strength, Moby *source, int reuse);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(Moby *moby, const MobyFlameConfig *config, float damage, unsigned int flags, PLAYER *player, int strength, int refresh, const MobyFlameEffect *effect, const VEC3 *offset);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, unsigned char flags);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, unsigned char restart, unsigned char loop, float start);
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

void CardGadgetBotEvent2_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer.player;
    EventParams *params = self->params;
    EventState *state = self->state;
    Moby *controller = params->controller;
    Moby **cards;

    self->timer += dt;
    cards = Lvl05CardGameController_GetCards__Fv();
    Lvl05CardGameController_GetCenterCard__Fv();

    if (G_highStakes_SkipFowardToArena2
        && Lvl05CardGameController_CanActivate__FP4MobyT0(controller, params->trigger)) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    switch (self->mode) {
    case 0:
        if (self->phase == 0) {
            if (Lvl05CardGameController_CanActivate__FP4MobyT0(controller, params->trigger)) {
                if (Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(controller, D_L15_00296E98, D_L15_00296A78, 7)) {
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

                player->flags &= ~0x400;
                state->bots[0] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD2F32E52, 0xD2F32E52, params->botPlace, 0);
                state->bots[1] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD2F32E52, 0xD2F32E52, params->botPlace, 5);
                state->bots[2] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD2F32E52, 0xD2F32E52, params->botPlace, 0);
                state->bots[3] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD2F32E52, 0xD2F32E52, params->botPlace, 5);
                AddTo((VEC3 *)&state->bots[1]->pos, &D_L15_00296E38[0]);
                AddTo((VEC3 *)&state->bots[2]->pos, &D_L15_00296E38[1]);
                AddTo((VEC3 *)&state->bots[3]->pos, &D_L15_00296E38[2]);
                for (i = 0; i < 5; i++)
                    cards[i]->mode = 9;
                for (; i < 20; i++)
                    cards[i]->mode = 1;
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

            Lvl05CardGameController_SwitchToWideCam__Fv();
            if (result != 2) {
                self->mode = result == 0 ? 3 : 4;
                self->timer = 0.0f;
                self->phase = 0;
            }
            break;
        }
        CardGadgetBotEvent2_SetCamera__FP4Moby(self);
        CardGadgetBotEvent2_UpdatePlayers__Fv();
        if (self->phase == 0) {
            if (self->timer > 3.5f) {
                HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[4], 11, cards[18]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[6], 12, cards[4]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[11], 3, cards[6]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[18], 13, cards[11]);
                MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(ArabRussian_RussianGetInstance__Fv(), &D_L15_00296E78, 0.0f, 0, 0, 1, 0, 1);
                SetRussianMode(4);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (self->timer > 4.2f) {
                Lvl05CardGameController_Freeze__FP4Moby(ArabRussian_ArabGetInstance__Fv());
                SetArabMode(4);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            if (self->timer > 4.9f) {
                MATRIX4 place = { { {
                    { -1.0f, 0.0f, 0.0f, 0.0f },
                    { 0.0f, 1.0f, 0.0f, 0.0f },
                    { 0.0f, 0.0f, -1.0f, 0.0f },
                    { -3.5f, 2.0f, 4.0f, 1.0f },
                } } };

                state->missile = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xC44A1BE9, 0xC44A1BE9, &place, 0);
                self->phase = 3;
            }
        } else if (self->phase == 3) {
            if (self->timer > 5.4f) {
                CardGameMissile_Explode__FP4Moby(state->missile);
                SetSexyBotMode(4);
                self->phase = 4;
            }
        } else if (self->phase == 4) {
            if (self->timer > 5.8f) {
                MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(ArabRussian_RussianGetInstance__Fv(), &D_L15_00296E60, 0.0f, 0, 0, 0, 1, &G_mobyFlameDefaultEffect, 0);
                SetRussianMode(4);
                self->phase = 5;
            }
        } else if (self->phase == 5) {
            if (self->timer > 6.4f) {
                Lvl05CardGameController_Freeze__FP4Moby(ArabRussian_RussianGetInstance__Fv());
                SetRussianMode(4);
                self->phase = 6;
            }
        } else if (self->phase == 6) {
            if (self->timer > 7.6f) {
                VEC3 from;
                VEC3 to;

                HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(cards[3], 12, cards[8]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[8], 8, cards[14]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[14], 16, cards[15]);
                HighStakesCard_PassFaceDown__FP4Moby19HighStakesCardTypesT0(cards[15], 6, cards[3]);
                from = D_L15_00293978;
                to = D_L15_00293988;
                Lvl05CardGameController_Laser__FP4VEC3T0(&from, &to);
                SetBotMode(state, 1, 1);
                SetBotMode(state, 2, 1);
                self->phase = 7;
            }
        } else if (self->phase == 7) {
            if (self->timer > 8.5f) {
                SetBotMode(state, 0, 0);
                SetBotMode(state, 1, 0);
                SetBotMode(state, 2, 2);
                self->phase = 8;
            }
        } else if (self->phase == 8) {
            if (self->timer > 10.5f)
                self->phase = 9;
        } else if (self->phase == 9) {
            if (self->timer > 12.3f) {
                MATRIX4 place = { { {
                    { 0.0f, 0.0f, -1.0f, 0.0f },
                    { 0.0f, 1.0f, 0.0f, 0.0f },
                    { 1.0f, 0.0f, 0.0f, 0.0f },
                    { -5.0f, 0.5f, -1.6f, 1.0f },
                } } };

                state->missile = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xC44A1BE9, 0xC44A1BE9, &place, 0);
                SetBotMode(state, 0, 1);
                SetBotMode(state, 3, 1);
                self->phase = 10;
            }
        }
        break;
    }

    case 3:
        if (self->timer > 4.0f) {
            CardGadgetBotEvent2_Reward__Fv();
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
            CardGadgetBotEvent2_Reward__Fv();
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            break;
        }
        if (self->phase == 0) {
            if (state->missile != 0)
                CardGameMissile_Explode__FP4Moby(state->missile);
            self->phase = 1;
        }
        if (self->phase == 1) {
            MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(player->moby, &D_L15_00296E78, 0.0f, 0, 0, 1, 0, 1);
            SetBotMode(state, 0, 3);
            SetBotMode(state, 1, 3);
            SetBotMode(state, 2, 3);
            SetBotMode(state, 3, 3);
            self->phase = 2;
        } else if (self->phase == 2) {
            PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(player, player->maxHitPoints * D_L15_00296EB0, 0, 1, &self->pos, 0, self, 0);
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
