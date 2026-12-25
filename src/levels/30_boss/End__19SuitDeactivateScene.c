/* End__19SuitDeactivateScene -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the scene in which a suit shuts down: when the scene still owns the
 * camera, clears the flag of the suit and gives the camera and the controller
 * back to the player.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 left;                  /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct {
    char pad_00[0x38];
    Moby *controller;           /* 0x38 */
} KlunkParams;

typedef struct {
    char pad_00[0x20];
    int combatState;            /* 0x20 */
    char pad_24[0x58];
    int anim;                   /* 0x7C */
} KlunkState;

struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x6];
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    KlunkParams *params;        /* 0x54 */
    KlunkState *state;          /* 0x58 */
    char pad_5C[0x8];
    int flags;                  /* 0x64 */
};

typedef struct {
    MATRIX4 camera;             /* 0x00 */
    float time;                 /* 0x40 */
} SceneData;

typedef struct {
    char pad_00[0xC];
    SceneData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct {
    int unk_00;
    StateContext *context;      /* 0x04 */
} SuitDeactivateScene;

extern Moby *FinalBossFightController_GetCurrentSuit__FP4Moby(Moby *controller);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int system, void *callback, void *context);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void *CAMERA_GetSystemUpdateContext__F14CameraSystemID(int system);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int system, void *context);

static __inline__ void ReleaseCamera(Moby *controller)
{
    FinalBossFightController_GetCurrentSuit__FP4Moby(controller)->flags &= ~0x10;
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
    CONTROLLER_SetActiveContext__FUi(2);
}

void End__19SuitDeactivateScene(SuitDeactivateScene *self)
{
    StateContext *context = self->context;
    SceneData *data = context->data;
    KlunkParams *params = context->moby->params;

    if (CAMERA_GetSystemUpdateContext__F14CameraSystemID(0) == data) {
        ReleaseCamera(params->controller);
    }
}
