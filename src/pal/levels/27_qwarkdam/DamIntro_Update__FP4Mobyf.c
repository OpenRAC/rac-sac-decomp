/* DamIntro_Update__FP4Mobyf -- 592 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Plays the camera shots that open the dam level, blending from one to the next,
 * and hands control back to the player after the last one.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct MATRIX4 MATRIX4;
typedef struct BlendToCameraContext BlendToCameraContext;

typedef struct IntroParams {
    MATRIX4 *cameras[3];                    /* 0x00 */
} IntroParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x09];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x0D];
    IntroParams *params;                    /* 0x54 */
    BlendToCameraContext *blend;            /* 0x58 */
    char pad_5C[0x08];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x08];
    float timer;                            /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

typedef struct IntroShot {
    float blendRate;                        /* 0x00 */
    float duration;                         /* 0x04 */
} IntroShot;

extern PLAYER *g_pActivePlayer;
extern VEC3 g_zeroVec3;
extern IntroShot D_L27_00242810[];

extern void GCP_StartCodeControlled__FP6PLAYER(PLAYER *player);
extern void GCP_EndCodeControlled__FP6PLAYER(PLAYER *player);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_Reset__Fv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int id, void *fn, void *arg, const MATRIX4 *from, float rate, BlendToCameraContext *context);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

/* Holds the camera on a shot for as long as the table says. */
static __inline__ void HoldShot(Moby *self, short shot)
{
    self->phase = 1;
    self->timer = D_L27_00242810[shot].duration;
}

void DamIntro_Update__FP4Mobyf(Moby *self, float dt)
{
    IntroParams *params = self->params;
    BlendToCameraContext *blend = self->blend;

    if (self->mode == 0) {
        if (self->phase == 0) {
            GCP_StartCodeControlled__FP6PLAYER(g_pActivePlayer);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->cameras[0]);
            CONTROLLER_SetActiveContext__FUi(0x1000);
            self->phase = 1;
            return;
        } else if (self->phase == 1) {
            self->phase = 1;
        }
    }
    if (self->phase == 1) {
        self->timer -= 1.0f / 25.0f;
        if (self->timer <= 0.0f) {
            self->mode++;
            if (self->mode >= 3) {
                Moby *moby = g_pActivePlayer->moby;

                moby->pos.x = g_zeroVec3.x;
                moby->pos.z = g_zeroVec3.z;
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                CAMDRIVER_Reset__Fv();
                self->timer = 1.0f;
                CONTROLLER_SetActiveContext__FUi(2);
                GCP_EndCodeControlled__FP6PLAYER(g_pActivePlayer);
                self->flags |= 0x10;
                return;
            }
            self->phase = 0;
            self->timer = 1.0f;
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->cameras[self->mode], params->cameras[self->mode - 1], D_L27_00242810[self->mode].blendRate, blend);
        }
        if (self->mode >= 2 && self->timer <= 1.3f) {
            g_pActivePlayer->moby->pos.z -= 2.0f * (1.0f / 25.0f);
        }
    } else if (self->phase == 0) {
        self->timer += D_L27_00242810[self->mode].blendRate;
        if (self->timer <= 0.0f) {
            HoldShot(self, self->mode);
        }
    }
}
