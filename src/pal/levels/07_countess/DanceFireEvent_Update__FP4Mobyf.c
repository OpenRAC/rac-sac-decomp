/* DanceFireEvent_Update__FP4Mobyf -- 1832 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the fire dance with the Countess: starts the timed button section,
 * turns the camera during the dance, burns the Countess or the player
 * depending on the result, and flares the three fireplaces up and down.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[5];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct PLAYER {
    VEC4 right;                 /* 0x000 */
    VEC4 forward;               /* 0x010 */
    VEC4 up;                    /* 0x020 */
    VEC4 pos;                   /* 0x030 */
    char pad_40[0x220];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x14];
    float health;               /* 0x278 */
} PLAYER;

typedef struct DanceFireParams {
    Moby *trigger;              /* 0x00 */
    Moby *controller;           /* 0x04 */
    Moby *successSpot;          /* 0x08 */
    Moby *failSpot;             /* 0x0C */
    void *cameraMatrix;         /* 0x10 */
    Moby *fire;                 /* 0x14 */
    Moby *fireplaces[3];        /* 0x18 */
} DanceFireParams;

enum { FLARE_OFF, FLARE_UP, FLARE_DOWN };

typedef struct DanceFireState {
    float azimuth;              /* 0x00 */
    int unk_04;
    float flare;                /* 0x08 */
    unsigned char flareMode;    /* 0x0C */
} DanceFireState;

typedef struct FirePlaceParams {
    float scale;                /* 0x00 */
} FirePlaceParams;

typedef struct SPARK_ConeEmitter {
    VEC4 matrix[3];             /* 0x00 */
    float unk_30;
    float unk_34;
    float unk_38;
    float height;               /* 0x3C */
    void *config;               /* 0x40 */
} SPARK_ConeEmitter;

extern PLAYER *g_pActivePlayer;
extern float g_l3dc_dance_offset;
extern char G_mobyFlameDefaultEffect[];
extern int D_L07_0025B0B8;
extern VEC3 D_L07_0025B0C0;
extern VEC3 D_L07_0025B0D0;
extern char D_L07_00297B98[];
extern float D_L07_00298E38[3];
extern float D_L07_00298E48[3];
extern char D_L07_00298E58[];
extern float D_L07_00298E70[2];
extern char D_L07_00298E78[];
extern char D_L07_00298E90[];

extern Moby *Countess_GetInstance__Fv(void);
extern void Countess_SetMat__FP7MATRIX4i(void *matrix, int joint);
extern void Countess_SetTextureSet__Fi(int set);
extern void DanceGuest_Clap__Fv(void);
extern int Lvl03DanceController_CanActivate__FP4MobyT0(Moby *controller, Moby *trigger);
extern int Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *controller, const void *info, const void *input, unsigned char count);
extern void Lvl03DanceController_BeginAnimeWoosh__Fv(void);
extern void Lvl03DanceController_StopAnimeWoosh__Fv(void);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern float floorf(float x);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float f, int i, float g, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern void PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int force);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(Moby *moby, const void *config, float time, unsigned int flags, PLAYER *player, int strength, int loop, const void *effect, const VEC3 *offset);
extern void MobyBoneFlame_Spawn__FP4MobyUiUiPC4VEC3(Moby *moby, unsigned int first, unsigned int last, const VEC3 *offset);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(void *dst, const void *src);
extern void EmitParticles__FiPC17SPARK_ConeEmitteriff(int type, const SPARK_ConeEmitter *emitter, int count, float f0, float f1);
extern Moby *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern float FirePlace_GetInitialScale__FP4Moby(Moby *moby);

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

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

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

void DanceFireEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    DanceFireParams *params = self->params;
    DanceFireState *state = self->state;
    Moby *controller = params->controller;
    PLAYER *player = g_pActivePlayer;
    Moby *countess = Countess_GetInstance__Fv();
    unsigned int i;

    switch (self->mode) {
    case 0:
        if (Lvl03DanceController_CanActivate__FP4MobyT0(controller, params->trigger)
            && Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(controller, D_L07_00298E58, D_L07_00297B98, 2)) {
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->cameraMatrix);
            self->mode = 2;
            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x2A33533A, &params->fire->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            self->phase = 0;
        }
        break;

    case 2:
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 4.0f) {
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                Countess_SetMat__FP7MATRIX4i(controller, -1);
                self->phase = 1;
                self->timer = 0.0f;
            } else {
                return;
            }
        } else if (self->phase == 1) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 4.0f) {
                Lvl03DanceController_BeginAnimeWoosh__Fv();
                self->phase = 2;
            }
        }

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
            state->flareMode = FLARE_OFF;
            state->flare = 0.0f;
            Countess_SetMat__FP7MATRIX4i(spot, -1);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(player, spot);
            AddScaled(&countess->pos, &player->up, g_l3dc_dance_offset);
            Lvl03DanceController_StopAnimeWoosh__Fv();
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
        }
        break;

    case 3:
        if (self->phase == 0) {
            float time = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);

            if (time >= 0.6f && state->flareMode == FLARE_OFF) {
                state->flareMode = FLARE_UP;
            } else if (time >= 29.0f / 30.0f) {
                Countess_SetTextureSet__Fi(1);
                DanceGuest_Clap__Fv();
                MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(countess, D_L07_00298E78, 0.0f, 0, 0, 0, 1, G_mobyFlameDefaultEffect, 0);
                MobyBoneFlame_Spawn__FP4MobyUiUiPC4VEC3(countess, 25, 29, &D_L07_0025B0D0);
                self->phase = 1;
            }
        } else if (IsInMode(controller, 6)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }

        if (state->flareMode == FLARE_UP) {
            SPARK_ConeEmitter emitter;

            emitter.unk_30 = 0.0f;
            emitter.unk_38 = 0.3f;
            emitter.unk_34 = 0.2f;
            emitter.height = params->fire->pos.y;
            emitter.config = D_L07_00298E90;
            VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&emitter, params->fire);
            EmitParticles__FiPC17SPARK_ConeEmitteriff(D_L07_0025B0B8, &emitter, 15, 0.0f, 0.0f);

            state->flare += 2.0f * (1.0f / 25.0f);
            if (state->flare >= 1.0f) {
                state->flare = 1.0f;
                state->flareMode = FLARE_DOWN;
            }
        } else if (state->flareMode == FLARE_DOWN) {
            state->flare -= 2.0f * (1.0f / 25.0f);
            if (state->flare <= 0.0f) {
                state->flare = 0.0f;
                state->flareMode = FLARE_OFF;
            }
        }
        break;

    case 4:
        if (self->phase == 0) {
            float time = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);

            if (time >= 1.2f && state->flareMode == FLARE_OFF) {
                state->flareMode = FLARE_UP;
            } else if (time >= 1.5f) {
                MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(player->moby, D_L07_00298E78, 0.0f, 0, 0, 0, 1, G_mobyFlameDefaultEffect, 0);
                DanceGuest_Clap__Fv();
                PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(player->health * D_L07_00298E70[0], 0, 1, &self->pos, 0, self, 0);
                MobyBoneFlame_Spawn__FP4MobyUiUiPC4VEC3(player->moby, 25, 50, &D_L07_0025B0C0);
                self->phase = 1;
            }
        } else if (IsInMode(controller, 6)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }

        if (state->flareMode == FLARE_UP) {
            state->flare += 2.0f * (1.0f / 25.0f);
            if (state->flare >= 1.0f) {
                state->flare = 1.0f;
                state->flareMode = FLARE_DOWN;
            }
        } else if (state->flareMode == FLARE_DOWN) {
            state->flare -= 2.0f * (1.0f / 25.0f);
            if (state->flare <= 0.0f) {
                state->flare = 0.0f;
                state->flareMode = FLARE_OFF;
            }
        }
        break;
    }

    if (state->flareMode != FLARE_OFF) {
        for (i = 0; i < 3; i++) {
            Moby *fireplace = params->fireplaces[i];
            float base = LEVEL_GetBackupMobyMatrix__FPC4Moby(fireplace)->pos.x;
            float scale;

            fireplace->pos.x = Lerp(base, base - D_L07_00298E38[i], state->flare);
            scale = FirePlace_GetInitialScale__FP4Moby(fireplace);
            ((FirePlaceParams *)fireplace->params)->scale = Lerp(scale, D_L07_00298E48[i], state->flare);
        }
    }
}
