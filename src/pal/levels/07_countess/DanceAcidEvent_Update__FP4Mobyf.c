/* DanceAcidEvent_Update__FP4Mobyf -- 1840 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the acid fountain dance: points the camera at the fountain, starts the
 * button controller, turns the camera around the dancers and plays the winning
 * or losing exit.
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
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    unsigned char phase; /* 0x46 */
    char pad_47[0xD];
    struct DanceAcidParams *params; /* 0x54 */
    struct DanceAcidState *state; /* 0x58 */
    char pad_5C[0x14];
    float timer; /* 0x70 */
} Moby;

typedef struct DanceAcidParams {
    Moby *previousController; /* 0x00 */
    Moby *controller; /* 0x04 */
    Moby *loseSpot; /* 0x08 */
    Moby *winSpot; /* 0x0C */
    Moby *fountain; /* 0x10 */
    Moby *camera; /* 0x14 */
} DanceAcidParams;

typedef struct DanceAcidState {
    float azimuth; /* 0x00 */
    int unk_04; /* 0x04 */
    int sounds[2]; /* 0x08 */
} DanceAcidState;

typedef struct PLAYER {
    MATRIX4 matrix; /* 0x000 */
    char pad_040[0x220];
    Moby *moby; /* 0x260 */
} PLAYER;

typedef struct TimedButtonControllerSectionInfo {
    int animation; /* 0x00 */
} TimedButtonControllerSectionInfo;

struct SectionInput;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern VEC3 g_zeroVec3;
extern float g_l3dc_dance_offset;
extern const TimedButtonControllerSectionInfo D_L07_00298CC8;
extern const struct SectionInput D_L07_00297B90;

extern float sqrtf(float x);
extern float floorf(float x);
extern Moby *Countess_GetInstance__Fv(void);
extern void Countess_SetMat__FP7MATRIX4i(void *matrix, int animation);
extern int Lvl03DanceController_CanActivate__FP4MobyT0(Moby *controller, Moby *previous);
extern int Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *controller, const TimedButtonControllerSectionInfo *section, const struct SectionInput *inputs, unsigned char numInputs);
extern void Lvl03DanceController_BeginAnimeWoosh__Fv(void);
extern void Lvl03DanceController_StopAnimeWoosh__Fv(void);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *moby);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void AcidFountain_Activate__FP4Moby(Moby *fountain);
extern void AcidSmoke_Spawn__FP4MobyUiUiP4VEC3(Moby *moby, unsigned int bone, unsigned int count, VEC3 *offset);
extern void DanceGuest_Clap__Fv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int priority, float weight, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int priority, float weight, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int priority, float weight, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int priority, float weight, int blend);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *direction, float scale)
{
    out->x += direction->x * scale;
    out->y += direction->y * scale;
    out->z += direction->z * scale;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    m->forward = *forward;
    m->forward.w = 0.0f;
    Cross(&m->right, up, forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    BuildBasis(m, &m->forward, up);
}

static __inline__ void SetMode(Moby *self, int mode)
{
    self->mode = mode;
    self->phase = 0;
    self->timer = 0.0f;
}

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

void DanceAcidEvent_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    DanceAcidParams *params = self->params;
    DanceAcidState *state = self->state;
    Moby *controller = params->controller;
    PLAYER *player = g_pActivePlayer;
    Moby *countess = Countess_GetInstance__Fv();

    switch (self->mode) {
    case 0:
        if (!Lvl03DanceController_CanActivate__FP4MobyT0(controller, params->previousController)) {
            break;
        }
        CONTROLLER_SetActiveContext__FUi(0x80);
        AcidFountain_Activate__FP4Moby(params->fountain);
        self->mode = 2;
        self->timer = 0.0f;
        self->phase = 0;
        LookAt(&params->camera->matrix, &params->fountain->matrix.pos, &G_UpVector);
        CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera);
        state->sounds[0] = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
            0x6DBE0EA3, 0x6BC518BA, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        state->sounds[1] = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
            0x6DBE0EA3, 0xE40C014A, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        break;

    case 2:
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 3.0f) {
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                    0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                    controller, &D_L07_00298CC8, &D_L07_00297B90, 1);
                Lvl03DanceController_BeginAnimeWoosh__Fv();
                Countess_SetMat__FP7MATRIX4i(controller, D_L07_00298CC8.animation - 0x4F);
                self->timer = 0.0f;
                self->phase = 1;
            }
        } else {
            state->azimuth += -0.0250000004f;
            state->azimuth = WrapAngle(state->azimuth);
            CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(state->azimuth, 10000, 1.0f, 3);
            CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(2.0f, 10000, 1.0f, 3);
            CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(0.0f, 10000, 1.0f, 3);
            CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.3f, 10000, 1.0f, 3);
            CAMDRIVER_EnableControl__Fb(0);
            CAMDRIVER_SetCollision__FbN20(0, 0, 0);
            if (IsInMode(controller, 5)) {
                Moby *spot = 0;
                int result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);

                if (result == 0) {
                    spot = params->loseSpot;
                    SetMode(self, 3);
                } else if (result == 1) {
                    spot = params->winSpot;
                    SetMode(self, 4);
                }
                state->unk_04 = 0;
                Countess_SetMat__FP7MATRIX4i(spot, -1);
                PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(player, spot);
                AddScaled(&countess->matrix.pos, &player->matrix.forward, g_l3dc_dance_offset);
                Lvl03DanceController_StopAnimeWoosh__Fv();
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                    0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
            }
        }
        break;

    case 3:
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 1.25f) {
                VEC3 offset;

                DanceGuest_Clap__Fv();
                offset.x = g_zeroVec3.x;
                offset.y = g_zeroVec3.y;
                offset.z = g_zeroVec3.z;
                AcidSmoke_Spawn__FP4MobyUiUiP4VEC3(countess, 75, 6, &offset);
                self->phase = 1;
            }
        }
        if (IsInMode(controller, 6)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;

    case 4:
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 1.25f) {
                VEC3 offset;

                DanceGuest_Clap__Fv();
                offset.x = g_zeroVec3.x;
                offset.y = g_zeroVec3.y;
                offset.z = g_zeroVec3.z;
                AcidSmoke_Spawn__FP4MobyUiUiP4VEC3(g_pActivePlayer->moby, 75, 9, &offset);
                self->phase = 1;
            }
        }
        if (IsInMode(controller, 6)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}
