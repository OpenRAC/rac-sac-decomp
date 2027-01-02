/* Lvl01Timing09_Update__FP4Mobyf -- 1632 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the last timing section: hands control to its button controller, swings
 * the camera, then lets the player leave for the next level or takes damage.
 *
 * The retail code itself tests phase < 4 again inside the branch for phase 2,
 * where the test is redundant.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct AnimSub {
    char pad_00[0x10];
    float speed; /* 0x10 */
} AnimSub;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 up; /* 0x20 */
    VEC4 pos; /* 0x30 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    unsigned char phase; /* 0x46 */
    char pad_47[0x1];
    AnimSub *sub; /* 0x48 */
    char pad_4C[0x8];
    struct Timing09Params *params; /* 0x54 */
    struct Timing09State *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0x8];
    float timer; /* 0x70 */
} Moby;

typedef struct Timing09Params {
    Moby *previousController; /* 0x00 */
    Moby *controller; /* 0x04 */
    Moby *trigger; /* 0x08 */
    Moby *obsolete[3]; /* 0x0C */
} Timing09Params;

typedef struct Timing09State {
    float delay; /* 0x00 */
} Timing09State;

typedef struct CameraSwing {
    float speed; /* 0x00 */
    float from; /* 0x04 */
    float to; /* 0x08 */
} CameraSwing;

typedef struct State {
    char pad_00[0x4];
} State;

typedef struct StateMachine {
    char pad_00[0x204];
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos; /* 0x030 */
    char pad_03C[0x224];
    Moby *moby; /* 0x260 */
    char pad_264[0x10];
    float health; /* 0x274 */
    float maxHealth; /* 0x278 */
    char pad_27C[0x838];
    StateMachine states; /* 0xAB4 */
    State stateIdle; /* 0xCB8 */
} PLAYER;

typedef struct ApeTime {
    int unk_00;
    float deltaTime; /* 0x04 */
} ApeTime;

typedef struct SkillPointTempData {
    char pad_00[0xC];
    unsigned char perfectSection; /* 0x0C */
    unsigned char perfectLevel; /* 0x0D */
} SkillPointTempData;

extern PLAYER *g_pActivePlayer;
extern SkillPointTempData g_skillPointTempData;
extern CameraSwing D_L02_00249DC0[];
extern char D_L02_00249E00[];
extern char D_L02_002489E0[];
extern float D_L02_00249E18;
extern float D_L02_002120C8;
extern float D_L02_003471A8;
extern int D_L02_003471AC;

extern float floorf(float x);
extern ApeTime *Inst__3Ape(void);
extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int force);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int priority, float weight, int blend);
extern void CAMDRIVER_Reset__Fv(void);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int Lvl01TimingController_ShouldActivate__FP4Moby(Moby *moby);
extern void Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *from, Moby *to, const void *section, const void *inputs, unsigned char numInputs);
extern void Lvl01TimingLaser_PauseLasers__Fb(int pause);
extern void Lvl01TimingLaser_ResetLasers__Fv(void);
extern void TimedButtonController_BlockPreSequence__FP4Mobyb(Moby *moby, int block);
extern int TimedButtonController_InputSequenceFinished__FP4Moby(Moby *moby);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *moby);
extern void TimedButtonController_GiveExperienceBasedOnScore__Fv(void);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(int level);
extern void Lvl01Timing09_SwitchLevel__FP4Moby(Moby *moby);

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

static __inline__ float EvaluateSwing(const CameraSwing *swing, float t)
{
    float t2;

    if (t <= 0.0001f) {
        return swing->from;
    }
    if (t >= 0.999f) {
        return swing->to;
    }
    t2 = t * t;
    return (swing->to - swing->from) * (t2 * -2.0f * t + t2 * 3.0f) + swing->from;
}

static __inline__ void AddScaled(VEC3 *pos, const VEC4 *dir, float scale)
{
    pos->x += dir->x * scale;
    pos->y += dir->y * scale;
    pos->z += dir->z * scale;
}

static __inline__ int IsSequenceOver(const Moby *controller)
{
    return controller->mode == 5;
}

static __inline__ int IsControllerDone(const Moby *controller)
{
    return controller->mode == 6;
}

static __inline__ unsigned char IsPlayerDead(void)
{
    return g_pActivePlayer->health <= 0.0f;
}

void Lvl01Timing09_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    PLAYER *player = g_pActivePlayer;
    Timing09Params *params = self->params;
    Timing09State *state = self->state;
    Moby *controller = params->controller;
    CameraSwing *swing;
    unsigned int i;

    switch (self->mode) {
    case 0:
        self->mode = 1;
        break;

    case 1:
        if ((params->trigger->flags & 1) && !Lvl01TimingController_ShouldActivate__FP4Moby(controller)) {
            break;
        }
        SetActiveState__12StateMachineP5State(&player->states, &player->stateIdle);
        PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, controller);
        CAMDRIVER_EnableControl__Fb(0);
        for (i = 0; i < 3; i++) {
            MOBY_DestroyMoby__FP4MobybN21(params->obsolete[i], 1, 1, 1);
        }
        Lvl01TimingLaser_PauseLasers__Fb(1);
        Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(
            params->previousController, controller, D_L02_00249E00, D_L02_002489E0, 11);
        player->moby->sub->speed = 0.0f;
        self->mode = 2;
        self->timer = 0.0f;
        self->phase = 0;
        break;

    case 2:
        swing = &D_L02_00249DC0[self->phase];
        CAMDRIVER_EnableControl__Fb(0);
        if (self->phase == 0) {
            self->timer += swing->speed;
            self->timer = WrapAngle(self->timer);
            CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(self->timer, 11111, 1.0f, 3);
            if (controller->mode == 3) {
                TimedButtonController_BlockPreSequence__FP4Mobyb(controller, 1);
                if (TimedButtonController_InputSequenceFinished__FP4Moby(controller)) {
                    CAMDRIVER_Reset__Fv();
                    Lvl01TimingLaser_PauseLasers__Fb(0);
                    Lvl01TimingLaser_ResetLasers__Fv();
                    player->moby->sub->speed = 1.0f;
                    self->phase = 1;
                    self->timer = 0.0f;
                }
            }
        } else if (self->phase == 1) {
            state->delay += 1.0f / 25.0f;
            if (state->delay >= 1.5f) {
                TimedButtonController_BlockPreSequence__FP4Mobyb(controller, 0);
                self->phase = 2;
                self->timer = 0.0f;
            }
        } else if (self->phase == 2) {
            self->timer += swing->speed;
            if (self->timer > 1.0f) {
                self->timer = 1.0f;
            }
            CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(EvaluateSwing(swing, self->timer), 11111, 1.0f, 3);
            if (self->timer >= 1.0f) {
                if (self->phase < 4) {
                    self->phase++;
                    self->timer = 0.0f;
                }
            }
        }

        if (IsSequenceOver(controller)) {
            if (!TimedButtonController_DidPlayerSucceed__FP4Moby(controller)) {
                self->mode = 3;
                break;
            }
            if (g_skillPointTempData.perfectSection > 0 && g_skillPointTempData.perfectSection < 64) {
                HUD_oneLiner__FPCcUi(0, 1893);
                GLOBAL_SetFlagBit__FUiUcUc(24, 255, 2);
                g_skillPointTempData.perfectSection = 64;
            }
            self->phase = 0;
            self->mode = 5;
        }
        break;

    case 3:
        if (IsControllerDone(controller)) {
            if (!D_L02_003471AC) {
                D_L02_003471AC = 1;
                D_L02_003471A8 = D_L02_002120C8;
            }
            if (D_L02_003471A8 == D_L02_002120C8) {
                if (g_skillPointTempData.perfectLevel > 0 && g_skillPointTempData.perfectLevel < 64) {
                    HUD_oneLiner__FPCcUi(0, 1893);
                    GLOBAL_SetFlagBit__FUiUcUc(24, 255, 3);
                    g_skillPointTempData.perfectLevel = 64;
                } else {
                    self->mode = 4;
                    break;
                }
            }
            D_L02_003471A8 -= Inst__3Ape()->deltaTime;
            if (D_L02_003471A8 <= 0.0f) {
                self->mode = 4;
                D_L02_003471A8 = D_L02_002120C8;
            }
        }
        break;

    case 4:
        if (IsControllerDone(controller)) {
            TimedButtonController_GiveExperienceBasedOnScore__Fv();
            SetActiveState__12StateMachineP5State(&player->states, &player->stateIdle);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 2, 0.125f, 0, 1, 0.0f);
            self->mode = 6;
            Lvl01Timing09_SwitchLevel__FP4Moby(self);
        }
        break;

    case 5:
        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 1.6f) {
                PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
                    player->maxHealth * D_L02_00249E18, 0, 1, &self->pos, &self->up, self, 0);
                self->phase = 1;
            }
        } else if (IsControllerDone(controller) && !IsPlayerDead()) {
            TimedButtonController_GiveExperienceBasedOnScore__Fv();
            SetActiveState__12StateMachineP5State(&player->states, &player->stateIdle);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 2, 0.125f, 0, 1, 0.0f);
            self->mode = 6;
            Lvl01Timing09_SwitchLevel__FP4Moby(self);
        }
        break;

    case 6:
        AddScaled(&player->pos, &player->moby->up, 3.5f * (1.0f / 25.0f));
        break;

    case 7:
        UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(3);
        break;
    }
}
