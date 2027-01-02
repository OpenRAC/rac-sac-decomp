/* CutCam2_Activate__FP4Moby -- 992 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the cutscene camera: leaves first person or takes over the view, picks the
 * path or timed mode, aims at the target and prepares the blend from the game camera.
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

typedef struct CutCam2Params {
    float duration; /* 0x00 */
    char pad_04[0x4];
    void *path; /* 0x08 */
    struct Moby *target; /* 0x0C */
    char pad_10[0x1];
    unsigned char blendIn; /* 0x11 */
    char pad_12[0x6];
    float blendTime; /* 0x18 */
} CutCam2Params;

typedef struct CutCam2State {
    VEC3 forward; /* 0x00 */
    VEC3 pos; /* 0x0C */
    float blendRate; /* 0x18 */
    float blend; /* 0x1C */
    unsigned char leftFirstPerson; /* 0x20 */
} CutCam2State;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    unsigned char phase; /* 0x46 */
    char pad_47[0xD];
    struct CutCam2Params *params; /* 0x54 */
    struct CutCam2State *state; /* 0x58 */
    char pad_5C[0x14];
    float timer; /* 0x70 */
} Moby;

typedef struct PLAYER PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void CutCam2_PathSetup__FP4Moby(Moby *self);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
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
    Subtract((VEC3 *)&m->forward, (const VEC3 *)target, (const VEC3 *)&m->pos);
    Normalize(&m->forward);
    BuildBasis(m, &m->forward, up);
}

void CutCam2_Activate__FP4Moby(Moby *self)
{
    if (self->mode == 0) {
        CutCam2Params *params = self->params;
        CutCam2State *state = self->state;

        if (FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer)) {
            FIRSTPERSON_ExitState__FP6PLAYERb(g_pActivePlayer, 0);
            state->leftFirstPerson = 1;
        } else {
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
        }
        if (params->path != 0) {
            CutCam2_PathSetup__FP4Moby(self);
            self->mode = 2;
        } else {
            self->timer = params->duration;
            self->mode = 3;
        }
        if (params->target != 0) {
            LookAt(&self->matrix, &params->target->matrix.pos, &G_UpVector);
        }
        if (params->blendIn) {
            Copy3(&state->forward, (const VEC3 *)&self->matrix.forward);
            Copy3(&state->pos, (const VEC3 *)&self->matrix.pos);
            CopyMatrix(&self->matrix, CAMDRIVER_GetWorldMatrix__Fv());
            state->blendRate = 1.0f / (params->blendTime * 25.0f);
            state->blend = 0.0f;
            self->mode = 1;
        }
        CONTROLLER_SetActiveContext__FUi(0);
    }
}
