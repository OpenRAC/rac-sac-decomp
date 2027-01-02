/* DanceArmorEvent_Update__FP4Mobyf -- 1592 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the armor event of the Countess dance: the armor rises with glowing eyes,
 * the camera circles during the button sequence, then the armor attacks and the
 * event ends according to whether the player succeeded.
 * The retail code has two copies of the closing step, one for failure and one for
 * success, and stores the identity position before the real one; both are kept.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 right, forward, up, pos; } MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[4];
    unsigned int color;                     /* 0x6C */
    float timer;                            /* 0x70 */
} Moby;

typedef struct DanceArmorLinks {
    Moby *armor;                            /* 0x00 */
    Moby *controller;                       /* 0x04 */
    Moby *eyes;                             /* 0x08 */
} DanceArmorLinks;

typedef struct DanceArmorState {
    float azimuth;                          /* 0x00 */
} DanceArmorState;

typedef struct PLAYER {
    char pad_00[0x278];
    float maxHealth;                        /* 0x278 */
} PLAYER;

enum { DANCE_WAIT, DANCE_INTRO, DANCE_PLAY, DANCE_FAILED, DANCE_SUCCEEDED };

extern const MATRIX4 g_identityMatrix;
extern PLAYER *g_pActivePlayer;
extern const VEC3 D_L07_00298D00;
extern const float D_L07_00298D10[2];
extern const char D_L07_00298D18[];
extern const float D_L07_00298D30;
extern const char g_cs_input_sequences[];

extern Moby *Countess_GetInstance__Fv(void);
extern void Countess_SetMat__FP7MATRIX4i(Moby *moby, int index);
extern int Lvl03DanceController_CanActivate__FP4MobyT0(Moby *moby, Moby *other);
extern void Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *moby, const void *info, const void *input, unsigned char index);
extern void Lvl03DanceController_BeginAnimeWoosh__Fv(void);
extern void Lvl03DanceController_StopAnimeWoosh__Fv(void);
extern void Lvl03DanceController_DoStarsEffect__Fb(int success);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *moby);
extern void Lvl03Armor_DrawEyes__FP4Mobyf(Moby *moby, float alpha);
extern void Lvl03Armor_Attack__FP4Moby(Moby *moby);
extern void DanceGuest_Clap__Fv(void);
extern const MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void CAMERA_Reset__Fv(void);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int camera, float time, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float damage, int type, int strength, const void *pos, const void *dir, Moby *source, int flag);
extern float floorf(float x);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ int IsControllerRunning(const Moby *moby)
{
    int running = 0;

    if (moby->flags & 1) {
        running = moby->mode >= 2;
    }
    return running;
}

static __inline__ int IsControllerDone(const Moby *moby)
{
    return moby->mode == 5;
}

/* Brings an angle back into the range -pi to pi. */
static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
}

void DanceArmorEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    DanceArmorLinks *links = (DanceArmorLinks *)self->params;
    DanceArmorState *state = (DanceArmorState *)self->state;
    Moby *controller = links->controller;
    Moby *countess = Countess_GetInstance__Fv();
    int done;

    switch (self->mode) {
    case DANCE_WAIT:
        if (self->phase == 0 && Lvl03DanceController_CanActivate__FP4MobyT0(controller, 0)) {
            CopyMatrix(&self->matrix, &g_identityMatrix);
            CopyVec3((VEC3 *)&self->matrix.pos, &D_L07_00298D00);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
            CONTROLLER_SetActiveContext__FUi(0);
            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x9342BBDF, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            self->mode = DANCE_INTRO;
            self->phase = 0;
            self->timer = 0.0f;
        }
        break;
    case DANCE_INTRO:
        if (self->phase == 0) {
            self->timer += 1.0f / 50.0f;
            if (self->timer > 1.0f) {
                self->timer = 1.0f;
            }
            self->matrix.pos.z = (5.0f - D_L07_00298D00.z) * self->timer + D_L07_00298D00.z;
            Lvl03Armor_DrawEyes__FP4Mobyf(links->armor, self->timer);
            links->eyes->color = 0xFF000000;
            if (self->timer >= 1.0f) {
                self->timer = 0.0f;
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            Lvl03Armor_DrawEyes__FP4Mobyf(links->armor, 1.0f);
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 1.0f) {
                CAMERA_Reset__Fv();
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(controller, D_L07_00298D18, g_cs_input_sequences, 0);
                Countess_SetMat__FP7MATRIX4i(controller, -1);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            unsigned char running = IsControllerRunning(controller);

            if (running) {
                self->mode = DANCE_PLAY;
                self->phase = 0;
            }
        }
        break;
    case DANCE_PLAY:
        done = IsControllerDone(controller);
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 4.0f) {
                Lvl03DanceController_BeginAnimeWoosh__Fv();
                self->phase = 1;
            }
        } else if (self->phase == 1 && done) {
            Lvl03DanceController_StopAnimeWoosh__Fv();
            CopyMatrix(&self->matrix, LEVEL_GetBackupMobyMatrix__FPC4Moby(self));
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
            self->phase = 2;
        }
        state->azimuth += -0.025f;
        state->azimuth = WrapAngle(state->azimuth);
        CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(state->azimuth, 10000, 1.0f, 3);
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(2.0f, 10000, 1.0f, 3);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(0.0f, 10000, 1.0f, 3);
        CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.3f, 10000, 1.0f, 3);
        CAMDRIVER_EnableControl__Fb(0);
        CAMDRIVER_SetCollision__FbN20(0, 0, 0);
        if (done) {
            int succeeded = TimedButtonController_DidPlayerSucceed__FP4Moby(controller) != 0;

            if (MOBY_GetMobyAnimTime__FPC4Moby(countess) >= D_L07_00298D10[succeeded]) {
                Lvl03Armor_Attack__FP4Moby(links->armor);
                DanceGuest_Clap__Fv();
                if (!TimedButtonController_DidPlayerSucceed__FP4Moby(controller)) {
                    Lvl03DanceController_DoStarsEffect__Fb(0);
                    self->mode = DANCE_FAILED;
                } else {
                    Lvl03DanceController_DoStarsEffect__Fb(1);
                    PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(g_pActivePlayer->maxHealth * D_L07_00298D30, 0, 1, &self->matrix.pos, 0, self, 0);
                    self->mode = DANCE_SUCCEEDED;
                }
                self->timer = 0.0f;
                self->phase = 0;
            }
        }
        break;
    case DANCE_FAILED:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(countess, 1)) {
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    case DANCE_SUCCEEDED:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(countess, 1)) {
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}
