/* OperaSeaGod_Update__FP4Mobyf -- 2484 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the opera sea god: it rises from the stage, waits until all of its
 * props are finished, then stands in a spotlight until the player comes to
 * kiss it.  The kiss plays behind a fade, and the god sinks and is removed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX43 {
    VEC3 left;
    VEC3 up;
    VEC3 forward;
    VEC3 pos;
} MATRIX43;

typedef struct MATRIX4 {
    float m[4][4];
} __attribute__((aligned(16))) MATRIX4;

typedef struct SpotlightParams {
    char pad_00[0xC];
    unsigned int color;         /* 0x0C */
} SpotlightParams;

typedef struct Spotlight Spotlight;
typedef struct State State;

typedef struct StateMachine {
    State *active;
} StateMachine;

typedef struct SeaGodState {
    char pad_00[0x20];
    Spotlight *spotlight;       /* 0x20 */
    int sound;                  /* 0x24 */
    unsigned char kissPlayed;   /* 0x28 */
} SeaGodState;

typedef struct SeaGodParams SeaGodParams;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 facing;                /* 0x20 */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x54 - 0x47];
    SeaGodParams *params;       /* 0x54 */
    SeaGodState *state;         /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                /* 0x70 */
    unsigned short drawFlags;   /* 0x74 */
} Moby;

struct SeaGodParams {
    int unk_00;
    void *camera;               /* 0x04 */
    char pad_08[0x10 - 0x8];
    Moby *props[8];             /* 0x10 */
};

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                   /* 0x030 */
    char pad_03C[0x260 - 0x3C];
    Moby *moby;                 /* 0x260 */
    char pad_264[0xAB8 - 0x264];
    StateMachine states;        /* 0xAB8 */
    char pad_ABC[0xB94 - 0xABC];
    char stateKiss[4];          /* 0xB94 */
} PLAYER;

extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;
extern const VEC3 G_DownVector;
extern const MATRIX4 g_identityMatrix;
extern PLAYER *g_pActivePlayer;
extern int G_invalidSoundHandle;
extern const SpotlightParams D_L18_002144D0;

extern void OperaSeaGod_SetEyePos__FP4Moby(Moby *moby);
extern int OperaController_AnyEnemiesAlive__Fv(void);
extern void OperaHelp_NotifySeaGodInTheMood__Fv(void);
extern void OperaHelp_NotifySeaGodKissed__Fv(void);
extern void OperaTicketManager_NotifySeaGodKissed__Fv(void);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *pos);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);
extern Spotlight *Spotlight_Create__FPC8MATRIX43PC15SpotlightParams(const MATRIX43 *matrix, const SpotlightParams *params);
extern void Spotlight_UpdateMatrix__FP9SpotlightPC8MATRIX43(Spotlight *light, const MATRIX43 *matrix);
extern float Spotlight_GetLength__FP9Spotlight(Spotlight *light);
extern SpotlightParams *Spotlight_GetParams__FP9Spotlight(Spotlight *light);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
struct DrawObj;
extern struct DrawObj *DRAW_DrawCone__FifPC8MATRIX43UiUifb(int sides, float radius, const MATRIX43 *matrix, unsigned int color, unsigned int material, float length, int capped);
extern void SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(int sides, float radius, const MATRIX43 *matrix, unsigned int color, unsigned int material, float length, int capped, int flag, int blend);
extern float CAMERA_GetDefaultFov__Fv(void);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC3 *target, float weight, float fov, int snap);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int id, char *text, char *text2, char *text3, int flag);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);

#define SEAGOD_SOUND_BANK 0x6DBE0EA3
#define SEAGOD_LOW  -9.5f
#define SEAGOD_HIGH 0.5f

static __inline__ void Vec3Copy(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void Vec3AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

static __inline__ void Matrix4Copy(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->m[2][0] = src->m[2][0];
    dst->m[2][1] = src->m[2][1];
    dst->m[2][2] = src->m[2][2];
    dst->m[2][3] = src->m[2][3];
    dst->m[0][0] = src->m[0][0];
    dst->m[0][1] = src->m[0][1];
    dst->m[0][2] = src->m[0][2];
    dst->m[0][3] = src->m[0][3];
    dst->m[1][0] = src->m[1][0];
    dst->m[1][1] = src->m[1][1];
    dst->m[1][2] = src->m[1][2];
    dst->m[1][3] = src->m[1][3];
    dst->m[3][0] = src->m[3][0];
    dst->m[3][1] = src->m[3][1];
    dst->m[3][2] = src->m[3][2];
    dst->m[3][3] = src->m[3][3];
}

static __inline__ float DistSqXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ int NearlyEqual(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

static __inline__ unsigned char IsTimerDone(const float *timer)
{
    unsigned char done = NearlyEqual(*timer, 1.0f);

    if (done)
        return 1;
    return 0;
}

#define SMOOTH_STEP(from, to, t) \
    ((t) <= 0.0001f ? (from) \
     : (t) >= 0.999f ? (to) \
     : ((t) * (t) * -2.0f * (t) + (t) * (t) * 3.0f) * ((to) - (from)) + (from))

/* Moves the god up onto the stage; true once the movement has finished. */
static __inline__ unsigned char RaiseGod(float *height, float *timer)
{
    *timer += 1.0f / 150.0f;
    if (*timer > 1.0f)
        *timer = 1.0f;
    *height = SMOOTH_STEP(SEAGOD_LOW, SEAGOD_HIGH, *timer);
    return IsTimerDone(timer);
}

/* Moves the god back below the stage; true once the movement has finished. */
static __inline__ unsigned char LowerGod(float *height, float *timer)
{
    *timer += 1.0f / 85.0f;
    if (*timer > 1.0f)
        *timer = 1.0f;
    *height = SMOOTH_STEP(SEAGOD_HIGH, SEAGOD_LOW, *timer);
    return IsTimerDone(timer);
}

static __inline__ void UpdateMoveSound(Moby *self, SeaGodState *state)
{
    if (!SOUND_IsHandleValid__FUi(state->sound))
        state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(SEAGOD_SOUND_BANK, 0xBE38A375, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    else
        SOUND_SetPosition__FUiPC4VEC3(state->sound, &self->pos);
}

static __inline__ void StopMoveSound(SeaGodState *state)
{
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 1);
        state->sound = G_invalidSoundHandle;
    }
}

/* A C++ bool result: one byte. */
typedef struct Bool8 {
    unsigned char value;
} Bool8;

static __inline__ Bool8 IsPropFinished(const Moby *prop)
{
    Bool8 finished = { 0 };

    if ((prop->flags & 1) && prop->timer >= 1.0f)
        finished.value = prop->mode == 1;
    return finished;
}

void OperaSeaGod_Update__FP4Mobyf(Moby *self, float dt)
{
    SeaGodParams *params = self->params;
    SeaGodState *state = self->state;
    MATRIX43 lightMatrix;

    Vec3Copy(&lightMatrix.forward, &G_DownVector);
    Vec3Copy(&lightMatrix.up, &G_AtVector);
    Vec3Copy(&lightMatrix.left, &G_LeftVector);
    lightMatrix.pos.x = self->pos.x;
    lightMatrix.pos.z = self->pos.z;
    lightMatrix.pos.y = 30.0f;

    if (self->mode == 0) {
        unsigned char done;

        done = RaiseGod(&self->pos.y, &self->timer);
        OperaSeaGod_SetEyePos__FP4Moby(self);
        UpdateMoveSound(self, state);
        if (done) {
            StopMoveSound(state);
            self->mode = 1;
        }
    } else if (self->mode == 1) {
        int finished = 1;
        unsigned int i;

        for (i = 0; i < 8; i++) {
            if (!IsPropFinished(params->props[i]).value) {
                finished = 0;
                break;
            }
        }
        if (finished) {
            self->timer = 0.0f;
            self->mode = 2;
        }
    } else if (self->mode == 2) {
        if (self->phase == 0) {
            if (OperaController_AnyEnemiesAlive__Fv())
                return;
            OperaHelp_NotifySeaGodInTheMood__Fv();

            if (state->spotlight == 0) {
                state->spotlight = Spotlight_Create__FPC8MATRIX43PC15SpotlightParams(&lightMatrix, &D_L18_002144D0);
            } else {
                unsigned int material;
                float length;
                float radius;
                unsigned int color;

                Spotlight_UpdateMatrix__FP9SpotlightPC8MATRIX43(state->spotlight, &lightMatrix);
                material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0, -1, 0, 0, 0, 0, 0, 3, 0, 0);
                length = Spotlight_GetLength__FP9Spotlight(state->spotlight);
                radius = length * 0.267807305f;
                color = (Spotlight_GetParams__FP9Spotlight(state->spotlight)->color & 0xFFFFFF) | 0x20000000;
                if (DRAW_DrawCone__FifPC8MATRIX43UiUifb(16, radius, &lightMatrix, color, material, length, 0))
                    SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(16, radius, &lightMatrix, 0x3FFFFFFF, material, length, 0, 0, 1);
            }

            CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(&self->pos, 8.0f, -CAMERA_GetDefaultFov__Fv(), 1);

            if (DistSqXZ(&g_pActivePlayer->pos, &self->pos) <= 100.0f) {
                HUD_PromptShow__FiPcN21i(0, GetStr__Fi(0x7B3), 0, 0, 0);
                if (CONTROLLER_GetButtonsPressed__FUi(2) & 0x20) {
                    MATRIX4 matrix;

                    SetActiveState__12StateMachineP5State(&g_pActivePlayer->states, (State *)g_pActivePlayer->stateKiss);
                    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera);
                    CONTROLLER_SetActiveContext__FUi(0);
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(g_pActivePlayer->moby, 0x11, 0.125f, 0, 1, 0.0f);
                    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(SEAGOD_SOUND_BANK, 0xE70355CD, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);

                    Matrix4Copy(&matrix, &g_identityMatrix);
                    Vec3AddScaled((VEC3 *)matrix.m[3], &self->pos, (const VEC3 *)&self->facing, 2.0f);
                    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);

                    self->timer = 0.0f;
                    self->phase = 1;
                }
            }
        } else if (self->phase == 1) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 1.5f) {
                FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
                if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
                    self->drawFlags &= ~2;
                    self->timer = 0.0f;
                    self->phase = 2;
                }
            }
        } else if (self->phase == 2) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 1.6f && self->timer <= 1.7f) {
                if (!state->kissPlayed) {
                    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(SEAGOD_SOUND_BANK, 0x6E6FC066, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                    state->kissPlayed = 1;
                }
                FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF0000FF, 0xFF, 0xFF, 2, 0);
            } else {
                FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0xFF, 0xFF, 2, 0);
            }
            if (self->timer >= 3.0f) {
                OperaHelp_NotifySeaGodKissed__Fv();
                OperaTicketManager_NotifySeaGodKissed__Fv();
                SetActiveState__12StateMachineP5State(&g_pActivePlayer->states, 0);
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                CONTROLLER_SetActiveContext__FUi(2);
                self->timer = 0.0f;
                self->mode = 3;
            }
        }
    } else if (self->mode == 3) {
        unsigned char done;

        FADEOVERLAY_Refresh__FUiUcUcUcb(0, 0x20, 0x20, 2, 0);
        done = LowerGod(&self->pos.y, &self->timer);
        UpdateMoveSound(self, state);
        OperaSeaGod_SetEyePos__FP4Moby(self);
        if (done) {
            StopMoveSound(state);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
