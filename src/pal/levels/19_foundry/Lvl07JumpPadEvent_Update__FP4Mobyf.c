/* Lvl07JumpPadEvent_Update__FP4Mobyf -- 624 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the jump pad's introduction: once the omni key is hacked the camera moves to
 * the pad, the pad starts, the bolts are shown with a hint and the camera returns.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct JumpPadEventParams {
    Moby *omniKey;                  /* 0x00 */
    Moby *jumpPad;                  /* 0x04 */
    MATRIX4 *padCamera;             /* 0x08 */
    MATRIX4 *boltCamera;            /* 0x0C */
    Moby *bolt;                     /* 0x10 */
} JumpPadEventParams;

typedef struct JumpPadEventState {
    unsigned char finished;         /* 0x00 */
} JumpPadEventState;

struct BlendToCameraContext;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern struct BlendToCameraContext D_L19_003BF0F8;
extern const char D_L19_002B6F68[];

extern int Lvl07JumpPadEvent_IsOmniKeyHacked__FP4Moby(Moby *self);
extern void JumpPad_Activate__FP4Moby(Moby *self);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int system, void (*update)(void), void *data, const MATRIX4 *matrix, float rate,
    struct BlendToCameraContext *context);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

#define SHOW_HELP(text, id, duration, a, b) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, duration, a, b); \
    } while (0)

/* Blends the camera over to another update function. */
static __inline__ void BlendCamera(void (*update)(void), void *data, const MATRIX4 *from)
{
    CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
        0, update, data, from, -1.0f / (0.5f * 25.0f), &D_L19_003BF0F8);
}

void Lvl07JumpPadEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    JumpPadEventParams *params = self->params;
    JumpPadEventState *state = self->state;

    switch (self->mode) {
    case 0:
        if (Lvl07JumpPadEvent_IsOmniKeyHacked__FP4Moby(self)) {
            if (state->finished) {
                JumpPad_Activate__FP4Moby(params->jumpPad);
                self->mode = 3;
            } else {
                const MATRIX4 *from = g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;

                BlendCamera(CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->padCamera,
                        from);
                CONTROLLER_SetActiveContext__FUi(0x200);
                self->timer = 0.0f;
                self->mode = 1;
            }
        }
        break;
    case 1:
        self->timer += 1.0f / 25.0f;
        if (params->jumpPad->mode == 2 && self->timer >= 1.0f) {
            JumpPad_Activate__FP4Moby(params->jumpPad);
        } else if (self->timer >= 3.0f) {
            self->timer = 0.0f;
            BlendCamera(CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->boltCamera,
                        params->padCamera);
            SHOW_HELP(D_L19_002B6F68, -360, 0xFFFFFFFF, 0, 0);
            self->mode = 2;
        }
        break;
    case 2:
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 4.0f) {
            self->timer = 0.0f;
            BlendCamera(CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0,
                        params->boltCamera);
            CONTROLLER_SetActiveContext__FUi(2);
            if (params->bolt != 0)
                params->bolt->flags |= 0x200000;
            state->finished = 1;
            self->mode = 3;
        }
        break;
    case 3:
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        break;
    }
}
