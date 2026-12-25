/* Begin__19SuitDeactivateScene -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the scene in which a suit shuts down: puts the camera 8 units in
 * front of the suit's torso, looking at it, gives the camera and the controller
 * to the scene, and flags the suit.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    float x;
    float y;
} VEC2;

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
extern void FinalBossFightController_GetSuitTorsoDirection__FP4MobyT0P4VEC2(Moby *controller, Moby *suit, VEC2 *out);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int system, void *context);
extern const VEC3 G_UpVector;

/* The horizontal direction opposite to the given one. */
static __inline__ void Backwards(VEC4 *out, const VEC2 *direction)
{
    out->x = -direction->x;
    out->z = -direction->y;
}

static __inline__ void Set(VEC4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void CopyVec3(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void Begin__19SuitDeactivateScene(SuitDeactivateScene *self)
{
    VEC2 torso;
    Moby *moby = self->context->moby;
    SceneData *data = self->context->data;
    KlunkParams *params = moby->params;
    Moby *suit = FinalBossFightController_GetCurrentSuit__FP4Moby(params->controller);
    MATRIX4 *camera = &data->camera;

    FinalBossFightController_GetSuitTorsoDirection__FP4MobyT0P4VEC2(params->controller, suit, &torso);
    Backwards(&camera->forward, &torso);
    camera->forward.y = 0.0f;
    Set(&camera->left, camera->forward.z, 0.0f, -camera->forward.x);
    CopyVec3(&camera->up, &G_UpVector);
    AddScaled(&camera->pos, &suit->matrix.pos, &camera->forward, -8.0f);
    camera->pos.y += 1.5f;
    camera->left.w = 0.0f;
    camera->up.w = 0.0f;
    camera->forward.w = 0.0f;
    camera->pos.w = 1.0f;
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, camera);
    CONTROLLER_SetActiveContext__FUi(0x1000);
    suit->flags |= 0x10;
    data->time = 0.0f;
}
