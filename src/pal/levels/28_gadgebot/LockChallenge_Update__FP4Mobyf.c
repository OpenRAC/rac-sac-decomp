/* LockChallenge_Update__FP4Mobyf -- 632 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a lock challenge: fades out and moves the gadget bots in when the trigger is
 * entered, waits for the lock to open, then brings them back and shows the exit camera.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                        /* 0x30 */
} MobyType;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float posW;                             /* 0x3C */
    MobyType *type;                          /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
} Moby;

typedef struct Trigger Trigger;

typedef struct LockChallengeParams {
    const Trigger *trigger;                 /* 0x00 */
    const MATRIX4 *exitPoint;               /* 0x04 */
    int unk_08;                             /* 0x08 */
    Moby *lock;                             /* 0x0C */
    const MATRIX4 *startPoint;              /* 0x10 */
    MATRIX4 *startCamera;                   /* 0x14 */
    MATRIX4 *exitCamera;                    /* 0x18 */
    float exitTime;                         /* 0x1C */
} LockChallengeParams;

extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const Trigger *trigger);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void GadgetBot_TeleportBots__FPC7MATRIX4bT1(const MATRIX4 *point, int first, int second);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *callback, void *arg);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int id, void *callback, void *arg, const MATRIX4 *from, float speed, void *context);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern int GadgetBotWidgetShared_IsWidget__FP4Moby(Moby *moby);
extern int GadgetBotWidgetShared_IsActive__FP4Moby(Moby *moby);
extern void LockChallenge_Finished__FP4Moby(Moby *moby);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void LockChallenge_Update__FP4Mobyf(Moby *self, float dt)
{
    LockChallengeParams *params = self->params;
    void *context = self->state;

    if (self->mode == 0) {
        if (self->phase == 0) {
            if (GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 2, 0);
            if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
                GadgetBot_TeleportBots__FPC7MATRIX4bT1(params->startPoint, 1, 1);
                if (params->startCamera != 0) {
                    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->startCamera);
                    self->mode = 1;
                    self->timer = 0.0f;
                } else {
                    self->mode = 2;
                }
            }
        }
    } else if (self->mode == 1) {
        if (CONTROLLER_GetButtonsPressedWithAnalog__FUi(1)) {
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, params->startCamera, -1.0f / (1.5f * 25.0f), context);
            self->mode = 2;
        }
    } else if (self->mode == 2) {
        Moby *lock = params->lock;

        if (GadgetBotWidgetShared_IsWidget__FP4Moby(lock)) {
            if (GadgetBotWidgetShared_IsActive__FP4Moby(lock)) {
                LockChallenge_Finished__FP4Moby(self);
            }
        } else if (lock->type->id != 0x1338F3CE && !(lock->flags & 1)) {
            LockChallenge_Finished__FP4Moby(self);
        }
    } else if (self->mode == 3) {
        if (self->phase == 0) {
            FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 2, 0);
            if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
                GadgetBot_TeleportBots__FPC7MATRIX4bT1(params->exitPoint, 1, 0);
                if (params->exitCamera != 0) {
                    CONTROLLER_SetActiveContext__FUi(0x1000);
                    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->exitCamera);
                    self->timer = 0.0f;
                    self->mode = 4;
                } else {
                    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                }
            }
        }
    } else if (self->mode == 4) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= params->exitTime) {
            CONTROLLER_SetActiveContext__FUi(2);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
