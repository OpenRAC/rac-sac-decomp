/* RonnCam_Update__FP4Mobyf -- 904 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Takes over the camera while the player is inside its trigger: starts from the place of the current
 * camera, then follows its line. Outside the trigger it gives the camera back. The retail code also
 * compares its position with the start of the line without using the answer.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

#define POS(m) ((VEC3 *)&(m)->matrix.pos)
#define LEFT(m) ((VEC3 *)&(m)->matrix.left)
#define UP(m) ((VEC3 *)&(m)->matrix.up)
#define FORWARD(m) ((VEC3 *)&(m)->matrix.forward)

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    u128 r0 = *(const u128 *)&src->left;
    u128 r1 = *(const u128 *)&src->up;
    u128 r2 = *(const u128 *)&src->forward;
    u128 r3 = *(const u128 *)&src->pos;

    *(u128 *)&dst->left = r0;
    *(u128 *)&dst->up = r1;
    *(u128 *)&dst->forward = r2;
    *(u128 *)&dst->pos = r3;
}

typedef struct CurvePoint {
    VEC3 pos;                               /* 0x00 */
    float distance;                         /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int count;                              /* 0x00 */
    CurvePoint *points;                     /* 0x04 */
} Curve;

typedef struct RonnCamParams {
    const void *trigger;                    /* 0x00 */
    Curve *curve;                           /* 0x04 */
} RonnCamParams;

typedef struct RonnCamState {
    float fov;                              /* 0x00 */
    char pad_04[8];
    MATRIX4 wanted;                         /* 0x0C */
    VEC3 offset;                            /* 0x4C */
} RonnCamState;

typedef struct BlendContext BlendContext;

typedef struct PLAYER {
    MATRIX4 matrix;
} PLAYER;

typedef void (*CameraCallback)(float *a, float *b, int system, void *data);
extern PLAYER *g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern BlendContext D_L11_003CADF8;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern void CAMERA_ReturnMatrixWithFovUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int system, void *data);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int system, void *data);

extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int system,
    CameraCallback callback, void *data);

extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int system,
    CameraCallback callback, void *data, const Moby *from, float step, BlendContext *context);

extern void RonnCam_UpdatePointThatCameraWantsToBe__FP4Moby(Moby *self);
extern void RonnCam_MoveCameraTowardTarget__FP4Moby(Moby *self);

/* Copies a matrix one number at a time. */
static __inline__ void CopyAxes(MATRIX4 *out, const MATRIX4 *m)
{
    out->forward.x = m->forward.x;
    out->forward.y = m->forward.y;
    out->forward.z = m->forward.z;
    out->forward.w = m->forward.w;
    out->left.x = m->left.x;
    out->left.y = m->left.y;
    out->left.z = m->left.z;
    out->left.w = m->left.w;
    out->up.x = m->up.x;
    out->up.y = m->up.y;
    out->up.z = m->up.z;
    out->up.w = m->up.w;
    out->pos.x = m->pos.x;
    out->pos.y = m->pos.y;
    out->pos.z = m->pos.z;
    out->pos.w = m->pos.w;
}

static __inline__ int IsNear(float a, float b)
{
    int near = 1;

    if (!(__builtin_fabsf(a - b) <= 0.00001f))
        near = 0;
    return near;
}

static __inline__ unsigned char IsSamePoint(const VEC3 *a, const VEC3 *b)
{
    unsigned char same = 0;

    if ((unsigned char)IsNear(a->x, b->x) && (unsigned char)IsNear(a->y, b->y)
        && __builtin_fabsf(a->z - b->z) <= 0.00001f)
        same = 1;
    return same;
}

void RonnCam_Update__FP4Mobyf(Moby *self, float dt)
{
    RonnCamParams *params = self->params;
    RonnCamState *state = self->state;
    VEC3 point;

    Copy3(&point, (const VEC3 *)&g_pActivePlayer->matrix.pos);
    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &point)) {
        switch (self->mode) {
        case 0: {
            const MATRIX4 *camera = g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;

            if (camera != 0) {
                Sub3(&state->offset, (const VEC3 *)&camera->pos, (const VEC3 *)&g_pActivePlayer->matrix.pos);
                CopyAxes(&self->matrix, camera);
            } else {
                CopyAxes(&self->matrix, &state->wanted);
            }
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                CAMERA_ReturnMatrixWithFovUpdateCallback__FPfT014CameraSystemIDPv, state);
            g_update_listener_override = 1;
            g_update_listener_overrideMat = self->matrix;
            self->mode = 1;
        }
        case 1:
            RonnCam_UpdatePointThatCameraWantsToBe__FP4Moby(self);
            RonnCam_MoveCameraTowardTarget__FP4Moby(self);
            if (IsSamePoint(POS(self), &params->curve->points[0].pos)) {
                /* The retail code does nothing here. */
            }
            break;
        }
    } else if (self->mode == 1) {
        self->mode = 0;
        CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0,
            CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, self, -1.0f / (0.5f * 25.0f), &D_L11_003CADF8);
        g_update_listener_override = 0;
    }
}
