/* ZillaBot_Update__FP4Mobyf -- 7212 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the giant robot boss for one frame: its intro, its missile, wave, charge,
 * building throw and mega beam attacks, the capacitor phase and its defeat, then
 * the camera, the beam sound, the colour and the boss bar. In the European release its
 * two descents to the mega beam take two seconds instead of one and two thirds.
 *
 * The full-timer result of a height move is tested twice, once to build the
 * helper's answer and once to act on it. While the camera has no matrix yet, the
 * listener matrix is still copied, from a null address.
 */

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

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

typedef struct MATRIX4 {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SpringParams SpringParams;
typedef struct Electric_Data Electric_Data;
typedef struct EnergyEmitterConfig EnergyEmitterConfig;
typedef struct BlendToCameraContext BlendToCameraContext;

typedef struct EnergyChargeGroup {
    char pad_00[0x68];
} EnergyChargeGroup;

typedef struct MobyAnimState {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnimState;

typedef struct Moby {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x45 - 0x40];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    MobyAnimState *anim;            /* 0x48 */
    char pad_4C[0x54 - 0x4C];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    int flags;                      /* 0x64 */
    char pad_68[0x6C - 0x68];
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
} Moby;

typedef struct ZillaBotParams {
    char pad_00[0x20];
    Moby *capacitors[3];            /* 0x20 */
} ZillaBotParams;

typedef struct ZillaBotState {
    float health;                   /* 0x000 */
    char pad_004[0x48 - 0x04];
    Electric_Data *electrics[3][3]; /* 0x048 */
    EnergyChargeGroup charge;       /* 0x06C */
    char pad_0D4[0x11C - 0xD4];
    VEC2 turn;                      /* 0x11C, the turn speed and the heading */
    VEC2 start;                     /* 0x124 */
    VEC2 end;                       /* 0x12C */
    VEC3 middle;                    /* 0x134 */
    float baseHeight;               /* 0x140 */
    char pad_144[0x148 - 0x144];
    float fallRate;                 /* 0x148 */
    char pad_14C[0x158 - 0x14C];
    float chargeTime;               /* 0x158 */
    float beamDepth;                /* 0x15C */
    float maxHealth;                /* 0x160 */
    float healthScale;              /* 0x164 */
    char pad_168[0x17C - 0x168];
    Moby *destroyedCapacitor;       /* 0x17C */
    Moby *building;                 /* 0x180 */
    float field_184;                /* 0x184 */
    float helpTime;                 /* 0x188 */
    float slideTime;                /* 0x18C */
    char pad_190[0x194 - 0x190];
    int beamSound;                  /* 0x194 */
    float listenerTime;             /* 0x198 */
    unsigned char location;         /* 0x19C */
    unsigned char shielded;         /* 0x19D */
    unsigned char stage;            /* 0x19E */
    char pad_19F[0x1A2 - 0x19F];
    unsigned char keepShield;       /* 0x1A2 */
    unsigned char beamPhase;        /* 0x1A3 */
    unsigned char nextAttack;       /* 0x1A4 */
    unsigned char capacitorsLeft;   /* 0x1A5 */
    unsigned char launched;         /* 0x1A6 */
    char pad_1A7;
    unsigned char holding;          /* 0x1A8 */
    char pad_1A9[0x1AE - 0x1A9];
    unsigned char field_1AE;        /* 0x1AE */
    unsigned char listenerActive;   /* 0x1AF */
    unsigned char finished;         /* 0x1B0 */
} ZillaBotState;

/* The rise to the next height of the capacitor phase slows down evenly. */
#define RISE_HEIGHT 7.3333335f
#define RISE_TIME 1.4333333f            /* seconds */
#define RISE_SLOWDOWN (2.0f * RISE_HEIGHT / (RISE_TIME * RISE_TIME))
#define RISE_SPEED (RISE_SLOWDOWN * RISE_TIME * (1.0f / 25.0f))

typedef struct HelpMessage {
    const char *text;               /* 0x00 */
    int id;                         /* 0x04 */
    unsigned int flags;             /* 0x08 */
    unsigned char field_0C;         /* 0x0C */
    unsigned char field_0D;         /* 0x0D */
} HelpMessage;

extern const char D_L05_00237970[];
extern const char D_L05_00237990[];
extern float D_L05_00238E38[];
extern SpringParams D_L05_00238E40;
extern float D_L05_00238EA8[];
extern const VEC3 D_L05_00238EC8;
extern const VEC3 D_L05_00238F00;
extern const VEC3 D_L05_00238F18;
extern EnergyEmitterConfig D_L05_00238F98;
extern const HelpMessage D_L05_00239058;
extern BlendToCameraContext D_L05_00336BF8;
extern MATRIX4 D_L05_00337510;
extern VEC3 g_zeroVec3;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern unsigned char g_skillPointTempData[];
extern int G_levelId;
extern int G_invalidSoundHandle;

extern float sqrtf(float x);
extern void HUD_HideAmmoCounter__FUi(unsigned int time);
extern void HUD_HideBoltCounter__FUi(unsigned int time);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void HUDBOSSBAR_Refresh__FffUc(float max, float value, unsigned char time);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_IsHelpShowingWith__Fi(int id);
extern int LevelMusic_IsVOPlayingOrQueued__Fv(void);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned anim, float blend, int a, int b, float start);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int id, void *update, void *arg, const MATRIX4 *from, float step, BlendToCameraContext *context);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *context);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(MATRIX4 *m, float *speed, float *target, unsigned flags, const SpringParams *spring);
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *m, float *speed, float *target, const VEC3 *point, const SpringParams *spring);
extern void GU_RotateAboutYSafe__FP7MATRIX4P4VEC2RC4VEC2RC12SpringParams(MATRIX4 *m, VEC2 *speed, const VEC2 *dir, const SpringParams *spring);
extern void Electric_Stop__FP13Electric_Data(Electric_Data *data);
extern void EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(EnergyChargeGroup *group, const EnergyEmitterConfig *config, float strength, const VEC3 *pos);
extern void PAR_ClearGroup__FP9PAR_Group(void *group);
extern int VID_IsMovieEnabled__Fv(void);
struct AglMovie;
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, int a, void (*done)(void *), void *context, int b, int c);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void NinjaSpawner_StartSpawning__Fv(void);
extern void NinjaSpawner_StopSpawning__Fv(void);
extern void ZillaBotNinja_ShrinkAll__Fv(void);
extern int ZillaBotMissile_AreAnyMissilesActive__Fv(void);
extern void ZillaBotWave_Launch__FP7MATRIX4(MATRIX4 *m);
extern Moby *ZillaBotWave_GetInstance__Fv(void);
extern void ZillaBotBldg_Pickup__FP4Moby(Moby *building);
extern void ZillaBotBldg_Launch__FP4Moby(Moby *building);
extern void ZillaBot_FireMissiles__FP4Moby(Moby *self);
extern void ZillaBot_DamageBuildingsNearPoint__FPC4VEC4(const VEC4 *point);
extern void ZillaBot_UpdateRelocate__FP4Moby(Moby *self);
extern void ZillaBot_UpdateTransition__FP4Moby(Moby *self);
extern void ZillaBot_UpdateStartPhaseTwo__FP4Moby(Moby *self);
extern void ZillaBot_UpdateElectricity__FbN30PbT4(int a, int b, int c, int d, unsigned char *e, unsigned char *f);
extern float ZillaBot_GetIdealMegaBeamDepth__FP4MobyPf(Moby *self, float *distance);
extern int ZillaBot_UpdateMegaBeam__FP4Moby(Moby *self);
extern void ZillaBot_MegaBeamMovieFinsihed__FPv(void *context);
extern void ZillaBot_EndMovieFinishedCB__FPv(void *context);
extern void ZillaBot_UpdateCamera__FP4Moby(Moby *self);
extern void ZillaBot_Moved__FP4Moby(Moby *self);
extern void func_L05_0D1C00(Moby *self, int mode);

static __inline__ int NearlyEqual(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

static __inline__ int NearlyZero(float a)
{
    return __builtin_fabsf(a) <= 0.00001f;
}

static __inline__ float SmoothStep(const float *from, const float *to, float t)
{
    float tt;

    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    tt = t * t;
    return (*to - *from) * (-2.0f * tt * t + 3.0f * tt) + *from;
}

static __inline__ void VEC_SmoothStep(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    out->x = SmoothStep(&from->x, &to->x, t);
    out->y = SmoothStep(&from->y, &to->y, t);
    out->z = SmoothStep(&from->z, &to->z, t);
}

static __inline__ void AdvanceTimer(float *timer, float step)
{
    *timer += step;
    if (*timer > 1.0f)
        *timer = 1.0f;
}

/* Advances the timer and eases the value; true once the timer is full. */
static __inline__ unsigned char EaseTo(float *value, float from, float to, float *timer, float step)
{
    unsigned char done;

    AdvanceTimer(timer, step);
    *value = SmoothStep(&from, &to, *timer);
    done = NearlyEqual(*timer, 1.0f);
    if (done)
        return 1;
    return 0;
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *dir, float s)
{
    out->x = a->x + dir->x * s;
    out->y = a->y + dir->y * s;
    out->z = a->z + dir->z * s;
}

static __inline__ void VEC2_FromVec3(VEC2 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void VEC2_Scale(VEC2 *v, float scale)
{
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ void VEC2_SetLength(VEC2 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 9.5367431640625e-07f)) {
        scale = length / sqrtf(scale);
        VEC2_Scale(v, scale);
    }
}

static __inline__ void VEC2_Normalize(VEC2 *v)
{
    VEC2_SetLength(v, 1.0f);
}

static __inline__ void VEC2_Direction(VEC2 *out, const VEC3 *from, const VEC3 *to)
{
    out->x = to->x - from->x;
    out->z = to->z - from->z;
}

/* Moves a point over the ground. */
static __inline__ void MoveFlat(VEC4 *pos, float x, float z)
{
    pos->x += x;
    pos->z += z;
}

static __inline__ void MoveForward(Moby *self, float distance)
{
    MoveFlat(&self->pos, self->forward.x * distance, self->forward.z * distance);
}

static __inline__ void TurnToHeading(Moby *self, ZillaBotState *state)
{
    GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams((MATRIX4 *)self, &state->turn.x, &state->turn.z, 0, &D_L05_00238E40);
}

static __inline__ void ShowHelp(const HelpMessage *help)
{
    HUDHELP_showHelp__FPCciUibT3(help->text, help->id, help->flags, help->field_0C != 0, help->field_0D != 0);
}

/* Stops the three bolts that connect the robot to the destroyed capacitor. */
static __inline__ void StopElectrics(ZillaBotState *state, ZillaBotParams *params)
{
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 3; i++) {
        if (params->capacitors[i] == state->destroyedCapacitor) {
            for (j = 0; j < 3; j++) {
                Electric_Stop__FP13Electric_Data(state->electrics[i][j]);
            }
            return;
        }
    }
}

static __inline__ MATRIX4 *GetCameraMatrix(void)
{
    if (g_cam_HasBeenUpdated)
        return &g_cam_worldMat;
    return 0;
}

static __inline__ void OverrideListener(const MATRIX4 *m)
{
    g_update_listener_override = 1;
    g_update_listener_overrideMat = *m;
}

static __inline__ int GetWorldIndex(void)
{
    if (G_levelId != 0)
        return (G_levelId - 1) / 3 + 1;
    return 0;
}

void ZillaBot_Update__FP4Mobyf(Moby *self, float dt)
{
    ZillaBotState *state = (ZillaBotState *)self->state;
    ZillaBotParams *params = (ZillaBotParams *)self->params;
    VEC3 target;
    unsigned char connected;
    unsigned char finished;
    int anim;
    float health;

    HUD_HideAmmoCounter__FUi(500);
    HUD_HideBoltCounter__FUi(500);
    if (state->finished)
        return;
    if (!state->keepShield)
        state->shielded = 0;
    state->helpTime += 1.0f / 25.0f;
    if (!HUDHELP_WasShown__Fi(-0xB) && state->helpTime >= 15.0f)
        HUDHELP_showHelp__FPCciUibT3(D_L05_00237970, -0xB, 0xFFFFFFFFu, 1, 0);
    state->holding = 0;
    state->field_184 -= 1.0f / 25.0f;

    switch (self->mode) {
    case 0:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0,
                CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, &D_L05_00337510, -1.0f / 50.0f, &D_L05_00336BF8);
            state->listenerTime = 0.0f;
            CONTROLLER_SetActiveContext__FUi(2);
            func_L05_0D1C00(self, 1);
            if (!HUDHELP_WasShown__Fi(-0xBA))
                HUDHELP_showHelp__FPCciUibT3(D_L05_00237990, -0xBA, 0xFFFFFFFFu, 1, 0);
        }
        break;
    case 1:
        ZillaBot_UpdateRelocate__FP4Moby(self);
        break;
    case 2:
        if (self->phase == 0) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0x16, 0.125f, 0, 1, 0.0f);
                self->phase = 1;
            }
        } else if (self->phase < 4) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(self) >= D_L05_00238EA8[self->phase - 1]) {
                ZillaBot_FireMissiles__FP4Moby(self);
                self->phase++;
            }
        } else if (self->phase == 4) {
            self->flags |= 0x800;
            if (!ZillaBotMissile_AreAnyMissilesActive__Fv()) {
                self->flags &= ~0x800;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0x17, 0.125f, 0, 1, 0.0f);
                self->phase++;
            }
        } else if (self->phase == 5) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1))
                func_L05_0D1C00(self, 1);
        }
        break;
    case 3:
        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(self) >= 1.0f)
                state->field_1AE = 1;
            TurnToHeading(self, state);
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0x1A, 0.125f, 0, 1, 0.0f);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            TurnToHeading(self, state);
            if (MOBY_GetMobyAnimTime__FPC4Moby(self) >= 0.36666667f) {
                self->phase = 3;
                ZillaBotWave_Launch__FP7MATRIX4((MATRIX4 *)self);
            }
        } else if (self->phase == 3) {
            if (!(ZillaBotWave_GetInstance__Fv()->flags & 1)) {
                self->phase = 4;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0x1B, 0.125f, 0, 1, 0.0f);
            }
        } else if (self->phase == 4) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1))
                func_L05_0D1C00(self, 1);
        }
        break;
    case 4:
        ZillaBot_DamageBuildingsNearPoint__FPC4VEC4(&self->pos);
        if (self->phase == 0) {
            self->timer -= 50.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
            if (self->timer <= 40.0f * (1.0f / 25.0f)) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0xB, 0.125f, 0, 1, 0.0f);
                self->phase = 1;
            }
            MoveForward(self, -self->timer);
        } else if (self->phase == 1) {
            self->timer -= 50.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
            if (self->timer <= 15.0f * (1.0f / 25.0f)) {
                state->baseHeight = self->pos.y;
                state->fallRate = 1.0f / self->timer;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0xD, 0.125f, 0, 1, 0.0f);
                self->phase = 2;
            } else {
                MoveForward(self, -self->timer);
            }
        } else if (self->phase == 2) {
            float ground;

            state->shielded = 1;
            self->timer -= 50.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
            if (self->timer < 0.0f)
                self->timer = 0.0f;
            ground = D_L05_00238E38[state->location] + 7.5f;
            self->pos.y = SmoothStep(&ground, &state->baseHeight, self->timer * state->fallRate);
            if (self->timer <= 0.0f) {
                if (state->stage == 0) {
                    if (state->health <= state->maxHealth * 0.575f)
                        func_L05_0D1C00(self, 6);
                    else
                        func_L05_0D1C00(self, 13);
                } else if (state->stage == 1) {
                    unsigned char idle = NearlyZero(state->chargeTime);

                    if (!idle || state->nextAttack == 10)
                        func_L05_0D1C00(self, 9);
                    else if (state->capacitorsLeft != 0)
                        func_L05_0D1C00(self, 8);
                    else
                        func_L05_0D1C00(self, 1);
                } else if (state->stage == 2) {
                    func_L05_0D1C00(self, 13);
                }
            } else {
                MoveForward(self, -self->timer);
            }
        }
        break;
    case 5:
        GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams((MATRIX4 *)self, &state->turn.x, &state->turn.z, &state->middle, &D_L05_00238E40);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            if (state->stage == 0) {
                if (state->nextAttack == 2 || state->nextAttack == 3)
                    func_L05_0D1C00(self, state->nextAttack);
                else
                    func_L05_0D1C00(self, 1);
            } else if (state->stage == 1) {
                unsigned char idle = NearlyZero(state->chargeTime);

                if (idle && state->nextAttack != 10)
                    func_L05_0D1C00(self, 1);
                else
                    func_L05_0D1C00(self, 9);
            } else if (state->stage == 2) {
                if (state->nextAttack == 2 || state->nextAttack == 3)
                    func_L05_0D1C00(self, state->nextAttack);
                else
                    func_L05_0D1C00(self, 1);
            }
        }
        break;
    case 6:
        ZillaBot_UpdateTransition__FP4Moby(self);
        break;
    case 7:
        ZillaBot_UpdateStartPhaseTwo__FP4Moby(self);
        break;
    case 8:
        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(self) >= 0.6666667f) {
                self->timer = 0.0f;
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            unsigned char sunk;

            state->shielded = 1;
            if (MOBY_GetMobyAnim__FPC4Moby(self) == 0x1C && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1))
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 7, 0.125f, 0, 1, 0.0f);
            self->pos.y += self->timer * -RISE_SPEED + RISE_SPEED;
            sunk = NearlyEqual(self->timer, 1.0f);
            if (sunk) {
                self->timer = 0.0f;
                self->phase = 2;
                state->baseHeight = self->pos.y;
            } else {
                AdvanceTimer(&self->timer, 1.0f / (RISE_TIME * 25.0f));
            }
        } else if (self->phase == 2) {
            state->shielded = 1;
            if (EaseTo(&self->pos.y, state->baseHeight, D_L05_00238E38[state->location] + 7.5f + 10.0f, &self->timer, 1.0f / (0.5f * 25.0f))) {
                VEC_Copy(&state->middle, (VEC3 *)&self->pos);
                self->phase = 3;
                self->timer = 0.0f;
            }
        } else if (self->phase == 3) {
            unsigned char arrived;

            state->shielded = 1;
            AdvanceTimer(&self->timer, 1.0f / (2.0f * 25.0f));
            target.x = D_L05_00238EC8.x;
            target.z = D_L05_00238EC8.z;
            target.y = D_L05_00238E38[state->location] + 7.5f + 10.0f;
            VEC_SmoothStep((VEC3 *)&self->pos, &state->middle, &target, self->timer);
            arrived = NearlyEqual(self->timer, 1.0f);
            if (arrived) {
                self->phase = 4;
                ZillaBot_UpdateElectricity__FbN30PbT4(0, 1, 0, 0, 0, 0);
            }
        } else if (self->phase == 4) {
            state->shielded = 1;
            connected = 0;
            ZillaBot_UpdateElectricity__FbN30PbT4(1, 0, 0, 0, 0, &connected);
            if (connected) {
                self->flags |= 0x400;
                NinjaSpawner_StartSpawning__Fv();
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
                self->timer = 0.0f;
                self->phase = 5;
            }
        } else if (self->phase == 5) {
            state->shielded = 1;
            ZillaBot_UpdateElectricity__FbN30PbT4(1, 0, state->destroyedCapacitor != 0, 0, 0, 0);
            if (state->destroyedCapacitor != 0) {
                StopElectrics(state, params);
                ZillaBotNinja_ShrinkAll__Fv();
                NinjaSpawner_StopSpawning__Fv();
                state->destroyedCapacitor = 0;
                state->capacitorsLeft--;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 7, 0.125f, 0, 1, 0.0f);
                self->phase = 6;
            }
        } else if (self->phase == 6) {
            state->shielded = 1;
            finished = 0;
            ZillaBot_UpdateElectricity__FbN30PbT4(1, 0, 0, 0, &finished, 0);
            if (finished) {
                ZillaBot_UpdateElectricity__FbN30PbT4(0, 0, 0, 1, 0, 0);
                func_L05_0D1C00(self, 9);
                return;
            }
        }
        break;
    case 9:
        if (self->phase == 0) {
            VEC2 dir;
            unsigned char arrived;

            state->shielded = 1;
            AdvanceTimer(&self->timer, 1.0f / (1.5f * 25.0f));
            self->pos.x = SmoothStep(&state->start.x, &state->end.x, self->timer);
            self->pos.z = SmoothStep(&state->start.z, &state->end.z, self->timer);
            target.x = state->end.x;
            target.z = state->end.z;
            target.y = self->pos.y;
            VEC2_Direction(&dir, (VEC3 *)&self->pos, &target);
            VEC2_Normalize(&dir);
            GU_RotateAboutYSafe__FP7MATRIX4P4VEC2RC4VEC2RC12SpringParams((MATRIX4 *)self, &state->turn, &dir, &D_L05_00238E40);
            arrived = NearlyEqual(self->timer, 1.0f);
            if (arrived) {
                self->phase = 1;
                self->timer = 0.0f;
                state->baseHeight = self->pos.y;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0xF, 0.125f, 0, 1, 0.0f);
                self->anim->speed = 0.5f;
                VEC2_FromVec3(&state->turn, &g_zeroVec3);
            }
        } else if (self->phase == 1) {
            state->shielded = 1;
            TurnToHeading(self, state);
            if (EaseTo(&self->pos.y, state->baseHeight, 0.5f, &self->timer, 1.0f / (2.0f * 25.0f))) {
                state->beamPhase = 0;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0x11, 0.125f, 0, 1, 0.0f);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            state->chargeTime += 1.0f / 25.0f;
            if (state->chargeTime >= 5.0f) {
                state->chargeTime = 0.0f;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0x12, 0.125f, 0, 1, state->chargeTime);
                self->phase = 3;
                PAR_ClearGroup__FP9PAR_Group(&state->charge);
            } else {
                VEC_AddScaled(&target, (VEC3 *)&self->pos, (VEC3 *)&self->up, D_L05_00238F00.y);
                VEC_AddScaled(&target, &target, (VEC3 *)&self->forward, D_L05_00238F00.z);
                EnergyCharge_UpdateEmitter__FP17EnergyChargeGroupPC19EnergyEmitterConfigfPC4VEC3(&state->charge, &D_L05_00238F98, self->timer * 0.2f, &target);
            }
            if (state->beamPhase == 0) {
                state->beamDepth = ZillaBot_GetIdealMegaBeamDepth__FP4MobyPf(self, 0);
                state->beamPhase = 1;
            }
            TurnToHeading(self, state);
        } else if (self->phase == 3) {
            TurnToHeading(self, state);
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
                state->beamPhase = 2;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0x13, 0.125f, 0, 1, 0.0f);
                self->phase = 4;
            }
        } else if (self->phase == 4) {
            ZillaBot_UpdateMegaBeam__FP4Moby(self);
        }
        break;
    case 10:
        if (self->phase == 0) {
            state->shielded = 1;
            TurnToHeading(self, state);
            if (EaseTo(&self->pos.y, state->baseHeight, 0.5f, &self->timer, 1.0f / (2.0f * 25.0f))) {
                if (VID_IsMovieEnabled__Fv()) {
                    VID_MovieRequest__FUibPFPv_vPviT1(5, 1, ZillaBot_MegaBeamMovieFinsihed__FPv, 0, 0, 1);
                    self->phase = 1;
                } else {
                    func_L05_0D1C00(self, 9);
                }
            }
        }
        break;
    case 11:
        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(self) >= 0.9f) {
                state->holding = 1;
                ZillaBotBldg_Pickup__FP4Moby(state->building);
            }
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(self) >= 0.43333334f) {
                state->launched = 1;
                ZillaBotBldg_Launch__FP4Moby(state->building);
                state->building = 0;
                self->phase = 2;
            } else {
                state->holding = 1;
            }
        } else if (self->phase == 2) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1))
                func_L05_0D1C00(self, 1);
        }
        break;
    case 12:
        OverrideListener(GetCameraMatrix());
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 0.25f) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0x1E, 0.125f, 0, 1, 0.0f);
                state->slideTime = 0.0f;
                self->timer = 0.0f;
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            float from;

            AdvanceTimer(&state->slideTime, 1.0f / (2.4f * 25.0f));
            from = D_L05_00238F18.x + 20.0f;
            self->pos.x = SmoothStep(&from, &D_L05_00238F18.x, state->slideTime);
            if (state->slideTime >= 1.0f && !HUDHELP_WasShown__Fi(D_L05_00239058.id))
                ShowHelp(&D_L05_00239058);
            ZillaBot_DamageBuildingsNearPoint__FPC4VEC4(&self->pos);
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 13.0f && HUDHELP_WasShown__Fi(D_L05_00239058.id) &&
                !HUDHELP_IsHelpShowingWith__Fi(D_L05_00239058.id) && !LevelMusic_IsVOPlayingOrQueued__Fv()) {
                if (!GLOBAL_GetFlagBitU16__FUiUc((GetWorldIndex() - 1) * 2, 4))
                    VID_MovieRequest__FUibPFPv_vPviT1(4, 1, ZillaBot_EndMovieFinishedCB__FPv, 0, 0, 1);
                else
                    ZillaBot_EndMovieFinishedCB__FPv(0);
                state->finished = 1;
            }
        }
        if (g_skillPointTempData[13] > 0 && g_skillPointTempData[13] < 0x40) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(0x19, 0xFF, 4);
            g_skillPointTempData[13] = 0x40;
        }
        break;
    case 13:
        state->shielded = 1;
        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(self) >= 1.3333334f) {
                unsigned int i;

                for (i = 0; i < 3; i++)
                    ZillaBot_FireMissiles__FP4Moby(self);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1))
                func_L05_0D1C00(self, 1);
        }
        break;
    case 14:
        if (self->phase == 0)
            self->phase = 1;
        if (CONTROLLER_GetButtonsPressed__FUi(2) || self->phase == 1) {
            state->shielded = 1;
            func_L05_0D1C00(self, 8);
        }
        break;
    }

    ZillaBot_UpdateCamera__FP4Moby(self);
    ZillaBot_Moved__FP4Moby(self);
    anim = MOBY_GetMobyAnim__FPC4Moby(self);
    if (anim != 0x12 && anim != 0x13 && SOUND_IsHandleValid__FUi(state->beamSound)) {
        SOUND_StopPositionalSound__FUib(state->beamSound, 0);
        state->beamSound = G_invalidSoundHandle;
    }
    health = state->health;
    self->color = MU_LerpColor__FUiUif(0xFF0000BB, 0xFF00BB00, state->healthScale * health);
    if (self->mode != 10 && self->mode != 6)
        HUDBOSSBAR_Refresh__FffUc(state->maxHealth, state->health, 0x4B);
    if (state->listenerActive && self->mode != 0) {
        state->listenerTime += 1.0f / 25.0f;
        if (state->listenerTime >= 2.0f) {
            g_update_listener_override = 0;
            state->listenerActive = 0;
        }
    }
}
