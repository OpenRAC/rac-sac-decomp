/* DanceChefEvent_Update__FP4Mobyf -- 1596 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one chef encounter of the dance: starts the button sequence, orbits the
 * camera while it plays, then lets the chef attack; depending on the outcome of
 * the sequence the attack is aimed at the countess or damages the player.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;
    VEC4 forward;
    VEC4 up;
    VEC4 pos;
} MATRIX4;

struct DanceChefParams;
struct DanceChefState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    struct DanceChefParams *params; /* 0x54 */
    struct DanceChefState *state;   /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct DanceChefParams {
    Moby *trigger;                  /* 0x00 */
    Moby *controller;               /* 0x04 */
    MATRIX4 *countessHitMatrix;            /* 0x08 */
    MATRIX4 *playerHitMatrix;         /* 0x0C */
    Moby *chef;                     /* 0x10 */
    void *camera;                   /* 0x14 */
} DanceChefParams;

typedef struct DanceChefState {
    float azimuth;                  /* 0x00 */
    float blend;                    /* 0x04 */
} DanceChefState;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_040[0x220];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x14];
    float maxHealth;                /* 0x278 */
} PLAYER;

typedef struct TimedButtonControllerSectionInfo {
    int startFrame;                 /* 0x00 */
} TimedButtonControllerSectionInfo;

enum { MODE_IDLE = 0, MODE_DANCE = 2, MODE_HIT_COUNTESS = 3, MODE_HIT_PLAYER = 4 };

#define DANCE_CAMERA 10000

extern PLAYER *g_pActivePlayer;
extern float g_l3dc_dance_offset;
extern VEC4 D_L07_00298D50;
extern TimedButtonControllerSectionInfo D_L07_00298D60[];
extern float D_L07_00298D78;
extern int D_L07_00297BA8[];

extern Moby *Countess_GetInstance__Fv(void);
extern void Countess_SetMat__FP7MATRIX4i(MATRIX4 *matrix, int frame);
extern unsigned char Lvl03DanceController_CanActivate__FP4MobyT0(Moby *controller, Moby *moby);
extern unsigned char Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
    Moby *controller, const TimedButtonControllerSectionInfo *sections, const void *inputs, unsigned char count);
extern void Lvl03DanceController_BeginAnimeWoosh__Fv(void);
extern void Lvl03DanceController_StopAnimeWoosh__Fv(void);
extern void Lvl03DanceController_DoStarsEffect__Fb(int onPlayer);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern void DanceGuest_Clap__Fv(void);
extern void DanceGuest_ChefAttack__FP4Moby(Moby *chef);
extern MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
    float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int force);
extern void Bolt_SetBoltPlayerThreshold__Ff(float distance);
extern float floorf(float x);

extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int camera, float time, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);

static __inline__ int Controller_IsPlaying(const Moby *controller)
{
    return (controller->flags & 1) && controller->mode >= 3;
}

static __inline__ unsigned char Controller_IsJudged(const Moby *controller)
{
    return controller->mode == 5;
}

static __inline__ unsigned char Controller_IsFinished(const Moby *controller)
{
    return controller->mode == 6;
}

static __inline__ void SetMode(Moby *self, int mode)
{
    self->mode = mode;
    self->phase = 0;
    self->timer = 0.0f;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

static __inline__ void LerpFromMatrix(VEC4 *out, const MATRIX4 *from, const VEC4 *to, float t)
{
    out->x = (to->x - from->pos.x) * t + from->pos.x;
    out->y = (to->y - from->pos.y) * t + from->pos.y;
    out->z = (to->z - from->pos.z) * t + from->pos.z;
}

void DanceChefEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    DanceChefParams *params = self->params;
    DanceChefState *state = self->state;
    Moby *controller = params->controller;
    PLAYER *player = g_pActivePlayer;
    Moby *countess = Countess_GetInstance__Fv();

    switch (self->mode) {
    case MODE_IDLE:
        if (Lvl03DanceController_CanActivate__FP4MobyT0(controller, params->trigger)) {
            if (Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                    controller, D_L07_00298D60, D_L07_00297BA8, 4)) {
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                    0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera);
                self->mode = MODE_DANCE;
                self->timer = 0.0f;
                self->phase = 0;
            }
        }
        break;

    case MODE_DANCE:
        if (self->phase == 0) {
            unsigned char playing = Controller_IsPlaying(controller);

            if (!playing) {
                break;
            }
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
            Countess_SetMat__FP7MATRIX4i(&controller->matrix, D_L07_00298D60[0].startFrame - 79);
            self->phase = 1;
            self->timer = 0.0f;
        } else if (self->phase == 1) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 4.0f) {
                Lvl03DanceController_BeginAnimeWoosh__Fv();
                self->phase = 2;
            }
        }

        state->azimuth += -0.025f;
        state->azimuth = WrapAngle(state->azimuth);
        CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(state->azimuth, DANCE_CAMERA, 1.0f, 3);
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(2.0f, DANCE_CAMERA, 1.0f, 3);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(0.0f, DANCE_CAMERA, 1.0f, 3);
        CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.3f, DANCE_CAMERA, 1.0f, 3);
        CAMDRIVER_EnableControl__Fb(0);
        CAMDRIVER_SetCollision__FbN20(0, 0, 0);

        if (Controller_IsJudged(controller)) {
            MATRIX4 *matrix = 0;
            int outcome;

            Bolt_SetBoltPlayerThreshold__Ff(0.001f);
            outcome = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);
            if (outcome == 0) {
                matrix = params->countessHitMatrix;
                SetMode(self, MODE_HIT_COUNTESS);
            } else if (outcome == 1) {
                matrix = params->playerHitMatrix;
                SetMode(self, MODE_HIT_PLAYER);
            }
            state->blend = 0.0f;
            Countess_SetMat__FP7MATRIX4i(matrix, -1);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(player, matrix);
            AddScaled(&countess->matrix.pos, &player->matrix.up, g_l3dc_dance_offset);
            Lvl03DanceController_StopAnimeWoosh__Fv();
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
            DanceGuest_Clap__Fv();
        }
        break;

    case MODE_HIT_COUNTESS:
        state->blend += 1.0f / 50.0f;
        if (state->blend > 1.0f) {
            state->blend = 1.0f;
        }
        LerpFromMatrix(&self->matrix.pos, LEVEL_GetBackupMobyMatrix__FPC4Moby(self), &D_L07_00298D50, state->blend);

        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 0.5f) {
                DanceGuest_ChefAttack__FP4Moby(params->chef);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(Countess_GetInstance__Fv()) >= 40.0f / 30.0f) {
                Lvl03DanceController_DoStarsEffect__Fb(0);
                self->phase = 2;
            }
        }
        if (Controller_IsFinished(controller)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;

    case MODE_HIT_PLAYER:
        state->blend += 1.0f / 50.0f;
        if (state->blend > 1.0f) {
            state->blend = 1.0f;
        }
        LerpFromMatrix(&self->matrix.pos, LEVEL_GetBackupMobyMatrix__FPC4Moby(self), &D_L07_00298D50, state->blend);

        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 2.25f) {
                DanceGuest_ChefAttack__FP4Moby(params->chef);
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(g_pActivePlayer->moby) >= 89.0f / 30.0f) {
                PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
                    player->maxHealth * D_L07_00298D78, 0, 1, &self->matrix.pos, 0, self, 0);
                Lvl03DanceController_DoStarsEffect__Fb(1);
                self->phase = 2;
            }
        }
        if (Controller_IsFinished(controller)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}
