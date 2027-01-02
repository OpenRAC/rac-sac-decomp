/* DamController_AlertPluggingLeak__FP4MobyT0 -- 1028 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the leak plugging scene: pauses the enemies, places the controller behind the
 * leak facing it, blends the camera there and remembers the leak and its plug.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    unsigned char phase; /* 0x46 */
    char pad_47[0xD];
    struct DamControllerParams *params; /* 0x54 */
    struct DamControllerState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0x8];
    float timer; /* 0x70 */
} Moby;

typedef struct DamControllerParams {
    Moby *spongeController; /* 0x00 */
    char pad_04[0x18];
    MATRIX4 *endCamera; /* 0x1C */
} DamControllerParams;

typedef struct BlendToCameraContext {
    char pad_00[0x6C];
} BlendToCameraContext;

typedef struct DamControllerState {
    BlendToCameraContext blend; /* 0x00 */
    Moby *leak; /* 0x6C */
    Moby *plug; /* 0x70 */
} DamControllerState;

typedef struct MobyRef {
    Moby *moby; /* 0x00 */
} MobyRef;

extern MobyRef D_L27_0020B730;
extern unsigned char D_L27_0020B735;
extern const VEC3 G_UpVector;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const VEC3 D_L27_002427B0;

extern float sqrtf(float x);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void DamSponge_PauseAll__FbP4Moby(int pause, Moby *except);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int id, void *fn, void *arg, const MATRIX4 *from, float speed, BlendToCameraContext *context);

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Moves a local offset into the space of a matrix. */
static __inline__ void TransformPoint(VEC4 *out, const MATRIX4 *m, const VEC3 *offset)
{
    AddScaled(out, &m->pos, &m->right, offset->x);
    AddScaled(out, out, &m->up, offset->y);
    AddScaled(out, out, &m->forward, offset->z);
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    m->forward = *forward;
    m->forward.w = 0.0f;
    Cross(&m->right, up, forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    BuildBasis(m, &m->forward, up);
}

void DamController_AlertPluggingLeak__FP4MobyT0(Moby *leak, Moby *plug)
{
    DamControllerState *state = D_L27_0020B730.moby->state;

    if (!D_L27_0020B735) {
        MOBY_SetEnemyCanUpdate__Fb(0);
        DamSponge_PauseAll__FbP4Moby(1, plug);
        TransformPoint(&D_L27_0020B730.moby->matrix.pos, &leak->matrix, &D_L27_002427B0);
        LookAt(&D_L27_0020B730.moby->matrix, &leak->matrix.pos, &G_UpVector);
        CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, D_L27_0020B730.moby,
            g_cam_HasBeenUpdated ? &g_cam_worldMat : 0, -1.0f / (1.25f * 25.0f), &state->blend);
        CONTROLLER_SetActiveContext__FUi(0x1000);
        plug->flags |= 0x10;
        state->leak = leak;
        state->plug = plug;
        D_L27_0020B730.moby->timer = 0.0f;
        D_L27_0020B730.moby->phase = 0;
        D_L27_0020B730.moby->mode = 2;
    }
}
