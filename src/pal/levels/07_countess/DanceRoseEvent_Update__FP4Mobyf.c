/* DanceRoseEvent_Update__FP4Mobyf -- 4588 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the rose section of the dance: starts the button section, circles the camera while it
 * plays, then shows the success or the failure ending and finishes the event or restarts the level.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 fwd;                               /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    struct RoseEventParams *params;         /* 0x54 */
    struct RoseEventState *state;           /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct RoseEventParams {
    Moby *previous;                         /* 0x00 */
    Moby *controller;                       /* 0x04 */
    MATRIX4 *successPlace;                  /* 0x08 */
    MATRIX4 *failurePlace;                  /* 0x0C */
} RoseEventParams;

typedef struct RoseEventState {
    float azimuth;                          /* 0x00 */
} RoseEventState;

typedef struct PLAYER {
    MATRIX4 matrix;                         /* 0x000 */
    char pad_040[0x220];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x10];
    float health;                           /* 0x274 */
    float maxHealth;                        /* 0x278 */
} PLAYER;

typedef struct SectionInfo {
    int startFrame;                         /* 0x00 */
} SectionInfo;

typedef struct SkillPointTempData {
    char pad_00[0xC];
    unsigned char rosePerfect;              /* 0x0C */
} SkillPointTempData;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern SkillPointTempData g_skillPointTempData;
extern float g_l3dc_dance_offset;
extern SectionInfo D_L07_00299150[];
extern char D_L07_00297BE0[];
extern float D_L07_00299168;
extern VEC3 D_L07_00299130;
extern VEC3 D_L07_00299140;

extern float floorf(float x);
extern float sqrtf(float x);
extern Moby *Countess_GetInstance__Fv(void);
extern void Countess_SetMat__FP7MATRIX4i(MATRIX4 *matrix, int frame);
extern void Countess_MatchAnim__Fv(void);
extern int Lvl03DanceController_CanActivate__FP4MobyT0(Moby *controller, Moby *previous);
extern int Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
    Moby *controller, const SectionInfo *info, const void *inputs, unsigned char count);
extern void Lvl03DanceController_BeginAnimeWoosh__Fv(void);
extern void Lvl03DanceController_StopAnimeWoosh__Fv(void);
extern void DanceRose_ActivateClankRose__Fv(void);
extern void DanceRoseEvent_Completed__FP4Moby(Moby *self);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern void TimedButtonController_GiveExperienceBasedOnScore__Fv(void);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int camera, float time, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_Reset__Fv(void);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void FADEOVERLAY_SetColor__FUiUcUc(unsigned int color, unsigned char alpha, unsigned char layer);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer,
    unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void SOUND_PauseAll__Fb(unsigned char pause);
extern void LEVEL_RequestRestart__Fv(void);

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 9.5367431640625e-07f) {
        return;
    }
    Scale(v, 1.0f / sqrtf(square));
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

/* Turns a matrix that stands at its position towards a target. */
static __inline__ void LookAt(MATRIX4 *matrix, const VEC3 *target, const VEC3 *up)
{
    Sub((VEC3 *)&matrix->fwd, target, (VEC3 *)&matrix->pos);
    Normalize((VEC3 *)&matrix->fwd);
    matrix->fwd.w = 0.0f;
    Cross((VEC3 *)&matrix->right, up, (VEC3 *)&matrix->fwd);
    matrix->right.w = 0.0f;
    Normalize((VEC3 *)&matrix->right);
    Cross((VEC3 *)&matrix->up, (VEC3 *)&matrix->fwd, (VEC3 *)&matrix->right);
    matrix->up.w = 0.0f;
}

/* Places the event at an offset from the player's body, looking at the player. */
static __inline__ void LookAtPlayer(Moby *self, const VEC3 *offset)
{
    PLAYER *player = g_pActivePlayer;
    MATRIX4 *body;
    VEC3 target;

    Copy(&target, (VEC3 *)&player->matrix.pos);
    target.y += 0.45f;
    body = &player->moby->matrix;
    AddScaled((VEC3 *)&self->matrix.pos, (VEC3 *)&body->pos, (VEC3 *)&body->right, offset->x);
    AddScaled((VEC3 *)&self->matrix.pos, (VEC3 *)&self->matrix.pos, (VEC3 *)&body->up, offset->y);
    AddScaled((VEC3 *)&self->matrix.pos, (VEC3 *)&self->matrix.pos, (VEC3 *)&body->fwd, offset->z);
    LookAt(&self->matrix, &target, &G_UpVector);
}

static __inline__ void SetMode(Moby *self, int mode)
{
    self->mode = mode;
    self->phase = 0;
    self->timer = 0.0f;
}

static __inline__ void ReleaseCamera(void)
{
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
        CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
    CAMDRIVER_Reset__Fv();
    CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(1.5f, 10000, 1.0f, 3);
    CAMDRIVER_EnableControl__Fb(0);
    CAMDRIVER_SetCollision__FbN20(0, 0, 0);
}

void DanceRoseEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    RoseEventParams *params = self->params;
    RoseEventState *state = self->state;
    Moby *controller = params->controller;
    PLAYER *player = g_pActivePlayer;
    Moby *countess = Countess_GetInstance__Fv();
    MATRIX4 *place;
    unsigned char finished;
    int result;
    int failed;

    switch (self->mode) {
    case 0:
        if (Lvl03DanceController_CanActivate__FP4MobyT0(controller, params->previous)) {
            if (Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                    controller, D_L07_00299150, D_L07_00297BE0, 11)) {
                DanceRose_ActivateClankRose__Fv();
                Lvl03DanceController_BeginAnimeWoosh__Fv();
                Countess_SetMat__FP7MATRIX4i(&controller->matrix, D_L07_00299150[0].startFrame - 79);
                self->mode = 2;
                self->phase = 0;
            }
        }
        break;

    case 2:
        state->azimuth += -0.025f;
        state->azimuth = WrapAngle(state->azimuth);
        CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(state->azimuth, 10000, 1.0f, 3);
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(2.0f, 10000, 1.0f, 3);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(0.0f, 10000, 1.0f, 3);
        CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.3f, 10000, 1.0f, 3);
        CAMDRIVER_EnableControl__Fb(0);
        CAMDRIVER_SetCollision__FbN20(0, 0, 0);
        finished = controller->mode == 5;
        if (finished) {
            result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);
            failed = 0;
            if (result == 1 && player->health <= player->maxHealth * D_L07_00299168) {
                failed = 1;
            }
            if (!failed) {
                TimedButtonController_GiveExperienceBasedOnScore__Fv();
                if (g_skillPointTempData.rosePerfect >= 1 && g_skillPointTempData.rosePerfect < 64) {
                    HUD_oneLiner__FPCcUi(0, 1893);
                    GLOBAL_SetFlagBit__FUiUcUc(25, 255, 5);
                    g_skillPointTempData.rosePerfect = 64;
                }
                LookAtPlayer(self, &D_L07_00299130);
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                    CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &self->matrix);
                place = params->successPlace;
                SetMode(self, 3);
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 105, 0.125f, 0, 1, self->timer);
                Countess_MatchAnim__Fv();
            } else {
                LookAtPlayer(self, &D_L07_00299140);
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                    CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &self->matrix);
                place = params->failurePlace;
                SetMode(self, 4);
            }
            Countess_SetMat__FP7MATRIX4i(place, -1);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(player, place);
            AddScaled((VEC3 *)&countess->matrix.pos, (VEC3 *)&countess->matrix.pos, (VEC3 *)&player->matrix.fwd,
                g_l3dc_dance_offset);
            Lvl03DanceController_StopAnimeWoosh__Fv();
        }
        break;

    case 3:
        if (self->phase == 0) {
            LookAtPlayer(self, &D_L07_00299130);
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 2.25f) {
                ReleaseCamera();
                self->phase = 1;
            }
        }
        if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 4.6f) {
            FADEOVERLAY_SetColor__FUiUcUc(0xFF000000, 32, 2);
            SOUND_PauseAll__Fb(1);
        }
        if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 4.83333349f) {
            DanceRoseEvent_Completed__FP4Moby(self);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;

    case 4:
        if (self->phase == 0) {
            LookAtPlayer(self, &D_L07_00299140);
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 2.0f) {
                ReleaseCamera();
                self->phase = 1;
            }
        }
        if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 6.0f) {
            FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 2, 0);
            if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
                LEVEL_RequestRestart__Fv();
            }
        }
        break;
    }
}
