/* DancePianoEvent_Update__FP4Mobyf -- 1096 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the piano event of the Countess dance: starts the timed button section,
 * turns the camera during the dance, then drops the piano and hurts the player
 * when the result calls for it, and removes the event when the controller is done.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct PLAYER {
    VEC4 right;                             /* 0x000 */
    VEC4 forward;                           /* 0x010 */
    VEC4 up;                                /* 0x020 */
    VEC4 pos;                               /* 0x030 */
    char pad_40[0x220];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x14];
    float health;                           /* 0x278 */
} PLAYER;

typedef struct DancePianoParams {
    Moby *trigger;                          /* 0x00 */
    Moby *controller;                       /* 0x04 */
    Moby *piano;                            /* 0x08 */
    Moby *successSpot;                      /* 0x0C */
    Moby *failSpot;                         /* 0x10 */
    Moby *cameraSpot;                       /* 0x14 */
} DancePianoParams;

typedef struct DancePianoState {
    float azimuth;                          /* 0x00 */
} DancePianoState;

extern PLAYER *g_pActivePlayer;
extern float g_l3dc_dance_offset;
extern int D_L07_00298F48[];
extern char D_L07_00297BC0[];
extern float D_L07_00298F60[];

extern Moby *Countess_GetInstance__Fv(void);
extern void Countess_SetMat__FP7MATRIX4i(void *matrix, int joint);
extern void DanceGuest_Clap__Fv(void);
extern void Lvl03Piano_Activate__FP4Mobyb(Moby *piano, int hitPlayer);
extern int Lvl03DanceController_CanActivate__FP4MobyT0(Moby *controller, Moby *trigger);
extern int Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *controller, const void *info, const void *input, unsigned char count);
extern void Lvl03DanceController_BeginAnimeWoosh__Fv(void);
extern void Lvl03DanceController_StopAnimeWoosh__Fv(void);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern float floorf(float x);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float f, int i, float g, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int flag);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void AddScaled(VEC4 *out, const VEC4 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

/* Brings an angle back into the range -pi to pi. */
static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
}

void DancePianoEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    DancePianoParams *params = self->params;
    DancePianoState *state = self->state;
    Moby *controller = params->controller;
    PLAYER *player = g_pActivePlayer;
    Moby *countess = Countess_GetInstance__Fv();

    switch (self->mode) {
    case 0:
        if (Lvl03DanceController_CanActivate__FP4MobyT0(controller, params->trigger)) {
            self->mode = 2;
            self->timer = 0.0f;
            self->phase = 0;
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->cameraSpot);
            Lvl03Piano_Activate__FP4Mobyb(params->piano, 0);
        }
        break;

    case 2:
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 4.0f) {
                Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(controller, D_L07_00298F48, D_L07_00297BC0, 7);
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                Lvl03DanceController_BeginAnimeWoosh__Fv();
                Countess_SetMat__FP7MATRIX4i(controller, D_L07_00298F48[0] - 79);
                self->phase = 1;
            }
        } else {
            state->azimuth += -0.025f;
            state->azimuth = WrapAngle(state->azimuth);
            CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(state->azimuth, 10000, 1.0f, 3);
            CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(2.0f, 10000, 1.0f, 3);
            CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(0.0f, 10000, 1.0f, 3);
            CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.3f, 10000, 1.0f, 3);
            CAMDRIVER_EnableControl__Fb(0);
            CAMDRIVER_SetCollision__FbN20(0, 0, 0);

            if (IsInMode(controller, 5)) {
                int result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);
                Moby *spot = 0;

                if (result == 0) {
                    spot = params->successSpot;
                    self->mode = 3;
                    self->timer = 0.0f;
                    self->phase = 0;
                } else if (result == 1) {
                    spot = params->failSpot;
                    self->mode = 4;
                    self->timer = 0.0f;
                    self->phase = 0;
                }
                Countess_SetMat__FP7MATRIX4i(spot, -1);
                PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(player, spot);
                AddScaled(&countess->pos, &player->up, g_l3dc_dance_offset);
                Lvl03DanceController_StopAnimeWoosh__Fv();
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
            }
        }
        break;

    case 3:
        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 1.0f) {
                DanceGuest_Clap__Fv();
                Lvl03Piano_Activate__FP4Mobyb(params->piano, 0);
                self->phase = 1;
            }
        } else if (IsInMode(controller, 6)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;

    case 4:
        if (self->phase == 0) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) >= 0.8f) {
                DanceGuest_Clap__Fv();
                Lvl03Piano_Activate__FP4Mobyb(params->piano, 1);
                PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(player->health * D_L07_00298F60[0], 0, 1, &self->pos, 0, self, 0);
                self->phase = 1;
            }
        } else if (IsInMode(controller, 6)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}
