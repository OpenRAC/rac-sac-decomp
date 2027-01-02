/* DanceSniperEvent_Update__FP4Mobyf -- 2300 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the sniper event of the Countess dance: the snipers take aim, the
 * player answers a timed button sequence while the camera circles, and the
 * snipers then either miss and are disabled or hit the player.
 */

#define NUM_SNIPERS 4.0f
#define FRAME_TIME (1.0f / 25.0f)

typedef struct VEC3 {
    float x, y, z;
} VEC3 __attribute__((aligned(16)));

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;
    VEC4 forward;
    VEC4 up;
    VEC4 pos;
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;
    char pad_40[5];
    unsigned char mode;  /* +0x45 */
    unsigned char phase; /* +0x46 */
    char pad_47[0xD];
    void *params; /* +0x54 */
    void *state;  /* +0x58 */
    char pad_5C[0x14];
    float timer; /* +0x70 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;
    char pad_40[0x238];
    float maxHealth; /* +0x278 */
} PLAYER;

typedef struct DanceSniperEventParams {
    Moby *trigger;       /* +0x00 */
    Moby *controller;    /* +0x04 */
    MATRIX4 *fireCamera; /* +0x08 */
    MATRIX4 *explosion;  /* +0x0C */
    Moby *snipers[4];    /* +0x10 */
    MATRIX4 *aimCamera;  /* +0x20 */
} DanceSniperEventParams;

typedef struct DanceSniperEventState {
    float azimuth; /* +0x00 */
} DanceSniperEventState;

typedef struct TimedButtonControllerSectionInfo {
    char pad_00[0x18];
    float damage; /* +0x18 */
} TimedButtonControllerSectionInfo;

typedef struct SectionInput SectionInput;

typedef struct ActivePlayer {
    PLAYER *player;
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern const TimedButtonControllerSectionInfo D_L07_002991E8;
extern const SectionInput D_L07_00297BD8[];

extern Moby *Countess_GetInstance__Fv(void);
extern void Countess_SetMat__FP7MATRIX4i(Moby *mat, int time);
extern void Countess_SetInFrontOfClank__Fv(void);
extern int Lvl03DanceController_CanActivate__FP4MobyT0(Moby *controller, Moby *trigger);
extern void Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
    Moby *controller, const TimedButtonControllerSectionInfo *info, const SectionInput *input,
    unsigned char count);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *controller);
extern void DanceSniper_Aim__FP4Moby(Moby *sniper);
extern void DanceSniper_Fire__FP4Mobyb(Moby *sniper, int hit);
extern void DanceSniper_Disable__FP4Moby(Moby *sniper);
extern void DanceSniper_SetAimHeight__Ff(float height);
extern void DanceSniperLaser_Spawn__FPC4VEC3T0bP4Moby(const VEC3 *from, const VEC3 *to, int flag,
                                                       Moby *owner);
extern void DanceGuest_Clap__Fv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern float floorf(float x);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float f, int i, float g, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *m, unsigned id);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern void PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
    float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int flag);

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

static __inline__ void Vec3_FromVec4(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Vec3_SetXZ(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->z = v->z;
}

static __inline__ void Vec3_Direction(VEC3 *out, const VEC4 *to, const VEC3 *from)
{
    out->x = to->x - from->x;
    out->y = to->y - from->y;
    out->z = to->z - from->z;
}

static __inline__ void Vec3_AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

static __inline__ void Vec4_AddScaled(VEC4 *v, const VEC4 *dir, float scale)
{
    v->x += dir->x * scale;
    v->y += dir->y * scale;
    v->z += dir->z * scale;
}

void DanceSniperEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    DanceSniperEventParams *params = self->params;
    DanceSniperEventState *state = self->state;
    Moby *controller = params->controller;
    PLAYER *player = g_pActivePlayer.player;
    Moby *countess = Countess_GetInstance__Fv();
    VEC3 from;
    VEC3 to;
    VEC3 target;
    unsigned int i;
    int result;

    switch (self->mode) {
    case 0:
        if (Lvl03DanceController_CanActivate__FP4MobyT0(controller, params->trigger)) {
            CONTROLLER_SetActiveContext__FUi(0);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->aimCamera);
            for (i = 0; i < NUM_SNIPERS; i++) {
                DanceSniper_Aim__FP4Moby(params->snipers[i]);
            }
            self->timer = 0.0f;
            self->mode = 2;
            self->phase = 0;
        }
        break;

    case 2:
        if (self->phase == 0) {
            self->timer += FRAME_TIME;
            if (self->timer >= 4.0f) {
                Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                    controller, &D_L07_002991E8, D_L07_00297BD8, 10);
                Countess_SetMat__FP7MATRIX4i(controller, -1);
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                    0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                Countess_SetMat__FP7MATRIX4i(controller, -1);
                self->phase = 1;
                self->timer = 0.0f;
            } else {
                break;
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
            result = TimedButtonController_DidPlayerSucceed__FP4Moby(controller);
            if (result == 0) {
                DanceSniper_SetAimHeight__Ff(0.65f);
                self->mode = 3;
                self->phase = 0;
                self->timer = 0.0f;
            } else if (result == 1) {
                DanceGuest_Clap__Fv();
                for (i = 0; i < NUM_SNIPERS; i++) {
                    DanceSniper_Fire__FP4Mobyb(params->snipers[i], 0);
                }
                self->mode = 4;
                self->phase = 0;
                self->timer = 0.0f;
                Vec3_FromVec4(&from, &g_pActivePlayer.player->matrix.pos);
                from.y += 0.3f;
                Vec3_Direction(&to, &params->snipers[0]->matrix.pos, &from);
                Vec3_AddScaled(&to, &from, &to, 0.2f);
                DanceSniperLaser_Spawn__FPC4VEC3T0bP4Moby(&to, &from, 0, 0);
                Vec3_Direction(&to, &params->snipers[1]->matrix.pos, &from);
                Vec3_AddScaled(&to, &from, &to, 0.2f);
                DanceSniperLaser_Spawn__FPC4VEC3T0bP4Moby(&to, &from, 0, 0);
            }
            Countess_SetInFrontOfClank__Fv();
            Vec4_AddScaled(&countess->matrix.pos, &player->matrix.up, 0.282f);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
        }
        break;

    case 3:
        if (self->phase == 0) {
            self->timer += FRAME_TIME;
            if (self->timer >= 2.0f) {
                for (i = 0; i < NUM_SNIPERS; i++) {
                    DanceSniper_Fire__FP4Mobyb(params->snipers[i], 1);
                }
                self->phase = 1;
                self->timer = 0.0f;
            }
        } else if (self->phase == 1) {
            self->timer += FRAME_TIME;
            if (self->timer >= 3.0f) {
                for (i = 0; i < NUM_SNIPERS; i++) {
                    DanceSniper_Disable__FP4Moby(params->snipers[i]);
                }
                DanceGuest_Clap__Fv();
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                    0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->fireCamera);
                Vec3_FromVec4(&from, &g_pActivePlayer.player->matrix.pos);
                from.y += 0.7f;
                Vec3_FromVec4(&target, &params->snipers[0]->matrix.pos);
                target.y += 0.7f;
                DanceSniperLaser_Spawn__FPC4VEC3T0bP4Moby(&from, &target, 0, params->snipers[0]);
                Vec3_SetXZ(&target, &params->snipers[1]->matrix.pos);
                DanceSniperLaser_Spawn__FPC4VEC3T0bP4Moby(&from, &target, 0, params->snipers[1]);
                self->phase = 2;
                self->timer = 0.0f;
            }
        } else if (self->phase == 2) {
            self->timer += FRAME_TIME;
            if (self->timer >= 2.5f) {
                ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(params->explosion, 0xEFD5ABFC);
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                    0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
                self->phase = 3;
            }
        } else if (self->phase == 3) {
            if (IsInMode(controller, 6)) {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
        break;

    case 4:
        if (self->phase == 0) {
            self->timer += FRAME_TIME;
            if (self->timer >= 0.1f) {
                for (i = 0; i < NUM_SNIPERS; i++) {
                    DanceSniper_Disable__FP4Moby(params->snipers[i]);
                }
                self->phase = 1;
                PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
                    player->maxHealth * D_L07_002991E8.damage, 0, 1, &self->matrix.pos, 0, self, 0);
            }
        } else if (self->phase == 1) {
            if (IsInMode(controller, 6)) {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            }
        }
        break;
    }
}
