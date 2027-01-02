/* ZillaBot_UpdateStartPhaseTwo__FP4Moby -- 2984 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the opening of the giant robot's second phase: it rises to the middle of the
 * arena, connects to its three capacitors, a camera shot shows it off, and the help
 * messages teach the player to destroy the first capacitor with a ninja.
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

typedef struct MATRIX4 {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Electric_Data Electric_Data;
typedef struct Electric_Config Electric_Config;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x46 - 0x3C];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x54 - 0x47];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                    /* 0x70 */
} Moby;

typedef struct ZillaBotParams {
    char pad_00[0x10];
    Moby *spawners[4];              /* 0x10 */
    Moby *capacitors[3];            /* 0x20 */
} ZillaBotParams;

typedef struct ZillaBotState {
    char pad_000[0x48];
    Electric_Data *electrics[3][3]; /* 0x048 */
    char pad_06C[0xD4 - 0x6C];
    VEC3 boltStart[3];              /* 0x0D4 */
    VEC3 boltEnd[3];                /* 0x0F8 */
    char pad_11C[0x134 - 0x11C];
    VEC3 startPos;                  /* 0x134 */
    char pad_140[0x17C - 0x140];
    Moby *destroyedCapacitor;       /* 0x17C */
    char pad_180[0x19C - 0x180];
    unsigned char location;         /* 0x19C */
    unsigned char shielded;         /* 0x19D */
    char pad_19E[0x1A5 - 0x19E];
    unsigned char capacitorsLeft;   /* 0x1A5 */
} ZillaBotState;

typedef struct HelpMessage {
    const char *text;               /* 0x00 */
    int id;                         /* 0x04 */
    unsigned int flags;             /* 0x08 */
    unsigned char field_0C;         /* 0x0C */
    unsigned char field_0D;         /* 0x0D */
} HelpMessage;

extern VEC3 G_UpVector;
extern Electric_Config D_L05_00203590;
extern const char D_L05_00237768[];
extern float D_L05_00238E38[];
extern const VEC3 D_L05_00238EC8;
extern const VEC3 D_L05_00238ED8;
extern const HelpMessage D_L05_00239058[];
extern const HelpMessage D_L05_00239078;
extern const HelpMessage D_L05_00239088;
extern const int D_L05_0023908C;
extern const HelpMessage D_L05_00239098;
extern const int D_L05_0023909C;
extern MATRIX4 D_L05_00337510;

extern float sqrtf(float x);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned anim, float blend, int a, int b, float start);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(Electric_Data *data, const Electric_Config *config, const VEC3 *start, const VEC3 *end, const VEC3 *up);
extern void Electric_Stop__FP13Electric_Data(Electric_Data *data);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *update, void *arg);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int HUDHELP_IsHelpShowingWith__Fi(int id);
extern int LevelMusic_IsVOPlayingOrQueued__Fv(void);
extern void ZillaBotNinja_Spawn__FP4VEC3bT1(VEC3 *pos, int a, int b);
extern void ZillaBotNinja_ShrinkAll__Fv(void);
extern void NinjaSpawner_HeyMakeMeANinja__FP4Moby(Moby *spawner);
extern void NinjaSpawner_StartSpawning__Fv(void);
extern void NinjaSpawner_StopSpawning__Fv(void);
extern void ZillaBot_UpdateElectricity__FbN30PbT4(int a, int b, int c, int d, unsigned char *e, unsigned char *f);
extern void func_L05_0D1C00(Moby *self, int mode);

static __inline__ int NearlyEqual(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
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

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void VEC_Cross(VEC3 *out, VEC3 *a, VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void VEC_Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void VEC_Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-07f)) {
        VEC_Scale(v, 1.0f / sqrtf(square));
    }
}

static __inline__ void SetPosition(MATRIX4 *m, const VEC3 *pos)
{
    VEC_Copy((VEC3 *)&m->pos, pos);
}

/* Builds the matrix of a camera that looks from its position at a point. */
static __inline__ void LookAt(MATRIX4 *m, const VEC3 *target, VEC3 *up)
{
    VEC_Sub((VEC3 *)&m->forward, target, (VEC3 *)&m->pos);
    VEC_Normalize((VEC3 *)&m->forward);
    m->forward.w = 0.0f;
    VEC_Cross((VEC3 *)&m->left, up, (VEC3 *)&m->forward);
    m->left.w = 0.0f;
    VEC_Normalize((VEC3 *)&m->left);
    VEC_Cross((VEC3 *)&m->up, (VEC3 *)&m->forward, (VEC3 *)&m->left);
    m->up.w = 0.0f;
}

/* Shows a help text that is not in the message table. */
#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFFu, 1, 0); \
    } while (0)

static __inline__ void ShowHelp(const HelpMessage *help)
{
    HUDHELP_showHelp__FPCciUibT3(help->text, help->id, help->flags, help->field_0C != 0, help->field_0D != 0);
}

/* Stops the three bolts that connect the robot to a capacitor. */
static __inline__ void StopElectrics(ZillaBotState *state, ZillaBotParams *params, Moby *capacitor)
{
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 3; i++) {
        if (params->capacitors[i] == capacitor) {
            for (j = 0; j < 3; j++) {
                Electric_Stop__FP13Electric_Data(state->electrics[i][j]);
            }
            return;
        }
    }
}

void ZillaBot_UpdateStartPhaseTwo__FP4Moby(Moby *self)
{
    ZillaBotParams *params = (ZillaBotParams *)self->params;
    ZillaBotState *state = (ZillaBotState *)self->state;
    VEC3 target;
    unsigned int i;
    unsigned int j;

    if (self->phase == 0) {
        unsigned char arrived;

        state->shielded = 1;
        AdvanceTimer(&self->timer, 1.0f / (2.0f * 25.0f));
        target.x = D_L05_00238EC8.x;
        target.z = D_L05_00238EC8.z;
        target.y = D_L05_00238E38[state->location] + 7.5f + 10.0f;
        VEC_SmoothStep(&self->pos, &state->startPos, &target, self->timer);
        arrived = NearlyEqual(self->timer, 1.0f);
        if (arrived) {
            self->phase = 1;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 7, 0.125f, 0, 1, 0.0f);
        }
    } else if (self->phase == 1) {
        state->shielded = 1;
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 4.0f) {
            for (i = 0; i < 3; i++) {
                VEC_Copy(&state->boltStart[i], &params->capacitors[i]->pos);
                state->boltStart[i].y += 0.0f;
                VEC_Copy(&state->boltEnd[i], &D_L05_00238EC8);
                state->boltEnd[i].y += 16.0f;
                for (j = 0; j < 3; j++) {
                    Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(state->electrics[i][j],
                        &D_L05_00203590, &state->boltStart[i], &state->boltEnd[i], &G_UpVector);
                }
            }
            self->timer = 0.0f;
            self->phase = 2;
        }
    } else if (self->phase == 2) {
        unsigned char connected;

        state->shielded = 1;
        connected = 0;
        ZillaBot_UpdateElectricity__FbN30PbT4(1, 0, 0, 0, 0, &connected);
        if (connected) {
            SetPosition(&D_L05_00337510, &D_L05_00238ED8);
            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(self, &target, 0, 0);
            LookAt(&D_L05_00337510, &target, &G_UpVector);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &D_L05_00337510);
            CONTROLLER_SetActiveContext__FUi(0);
            self->flags |= 0x400;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
            self->timer = 0.0f;
            self->phase = 3;
        }
    } else if (self->phase == 3) {
        ZillaBot_UpdateElectricity__FbN30PbT4(1, 0, 0, 0, 0, 0);
        if (!HUDHELP_WasShown__Fi(D_L05_00239058[1].id)) {
            ShowHelp(&D_L05_00239058[1]);
        } else {
            state->shielded = 1;
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 3.0f && !HUDHELP_IsHelpShowingWith__Fi(D_L05_00239058[1].id) &&
                !LevelMusic_IsVOPlayingOrQueued__Fv()) {
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                    CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                CONTROLLER_SetActiveContext__FUi(2);
                self->timer = 0.0f;
                self->phase = 4;
            }
        }
    } else if (self->phase == 4) {
        ZillaBot_UpdateElectricity__FbN30PbT4(1, 0, 0, 0, 0, 0);
        state->shielded = 1;
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 0.0f) {
            ShowHelp(&D_L05_00239078);
            ZillaBotNinja_Spawn__FP4VEC3bT1(&params->spawners[3]->pos, 1, 1);
            ZillaBotNinja_Spawn__FP4VEC3bT1(&params->spawners[1]->pos, 1, 0);
            self->timer = 0.0f;
            self->phase = 5;
        }
    } else if (self->phase == 5) {
        ZillaBot_UpdateElectricity__FbN30PbT4(1, 0, 0, 0, 0, 0);
        state->shielded = 1;
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 4.0f && HUDHELP_WasShown__Fi(-0x1BA) && !HUDHELP_IsHelpShowing__Fv() &&
            !LevelMusic_IsVOPlayingOrQueued__Fv()) {
            ShowHelp(&D_L05_00239088);
            NinjaSpawner_HeyMakeMeANinja__FP4Moby(params->spawners[0]);
            NinjaSpawner_HeyMakeMeANinja__FP4Moby(params->spawners[2]);
            NinjaSpawner_StartSpawning__Fv();
            self->phase = 6;
        }
    } else if (self->phase == 6) {
        if (!HUDHELP_IsHelpShowingWith__Fi(D_L05_0023908C) && !LevelMusic_IsVOPlayingOrQueued__Fv()) {
            SHOW_HELP(D_L05_00237768, -0xC);
            self->phase = 7;
        }
    } else if (self->phase == 7) {
        state->shielded = 1;
        ZillaBot_UpdateElectricity__FbN30PbT4(1, 0, state->destroyedCapacitor != 0, 0, 0, 0);
        if (state->destroyedCapacitor != 0) {
            ZillaBotNinja_ShrinkAll__Fv();
            NinjaSpawner_StopSpawning__Fv();
            if (!LevelMusic_IsVOPlayingOrQueued__Fv() && !HUDHELP_IsHelpShowing__Fv()) {
                StopElectrics(state, params, state->destroyedCapacitor);
                ShowHelp(&D_L05_00239098);
                state->destroyedCapacitor = 0;
                state->capacitorsLeft--;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 7, 0.125f, 0, 1, 0.0f);
                self->phase = 8;
            }
        }
    } else if (self->phase == 8) {
        unsigned char finished;

        state->shielded = 1;
        finished = 0;
        ZillaBot_UpdateElectricity__FbN30PbT4(1, 0, 0, 0, &finished, 0);
        if (finished && !HUDHELP_IsHelpShowingWith__Fi(D_L05_0023909C) &&
            !LevelMusic_IsVOPlayingOrQueued__Fv()) {
            ZillaBot_UpdateElectricity__FbN30PbT4(0, 0, 0, 1, 0, 0);
            func_L05_0D1C00(self, 10);
        }
    }
}
