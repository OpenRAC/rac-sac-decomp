/* CutCam2_Update__FP4Mobyf -- 2404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the second kind of cut camera: waits for the player to enter its trigger,
 * blends from the current view, follows its path while looking at its target,
 * then holds the last view for a while and finishes.
 * Adapted from rac-sac-decomp src/levels/shared/CutCamera_Update__FP4Mobyf.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct CutCam2State {
    VEC3 forward;               /* 0x00 */
    VEC3 pos;                   /* 0x0C */
    float blendRate;            /* 0x18 */
    float blend;                /* 0x1C */
    unsigned char needsInstall; /* 0x20 */
} CutCam2State;

struct Moby;

typedef struct CutCam2Params {
    float holdTime;             /* 0x00 */
    void *trigger;              /* 0x04 */
    void *path;                 /* 0x08 */
    struct Moby *target;        /* 0x0C */
    char pad_10[0x1C];
    unsigned char movesListener; /* 0x2C */
} CutCam2Params;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[5];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    CutCam2Params *params;      /* 0x54 */
    CutCam2State *state;        /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern float sqrtf(float x);
extern VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void CutCam2_Activate__FP4Moby(Moby *camera);
extern int CutCam2_PathUpdate__FP4Moby(Moby *camera);
extern void CutCam2_Finish__FP4Moby(Moby *camera);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);

static __inline__ float SmoothBlend(const float *a, const float *b, float t)
{
    if (t <= 0.0001f)
        return *a;
    if (t >= 0.999f)
        return *b;
    return (*b - *a) * (t * t * -2.0f * t + t * t * 3.0f) + *a;
}

static __inline__ void SmoothBlendVec(VEC4 *out, const VEC4 *a, const VEC3 *b, float t)
{
    out->x = SmoothBlend(&a->x, &b->x, t);
    out->y = SmoothBlend(&a->y, &b->y, t);
    out->z = SmoothBlend(&a->z, &b->z, t);
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Sub(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, (const VEC3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, (const VEC3 *)&m->right);
    m->up.w = 0.0f;
}

static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Sub(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    m->forward.w = 0.0f;
    BuildBasis(m, up);
}

void CutCam2_Update__FP4Mobyf(Moby *self, float dt)
{
    CutCam2Params *params = self->params;
    CutCam2State *state = self->state;

    if (self->mode == 0) {
        void *trigger = params->trigger;

        if (trigger != 0 && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(trigger, GAMETARGET_GetTargetPos__Fv()))
            CutCam2_Activate__FP4Moby(self);
        return;
    }
    if (params->movesListener) {
        g_update_listener_override = 1;
        g_update_listener_overrideMat = self->matrix;
    }
    if (state->needsInstall) {
        CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
        state->needsInstall = 0;
    }
    if (self->mode == 1) {
        MATRIX4 *view;

        state->blend += state->blendRate;
        if (state->blend > 1.0f)
            state->blend = 1.0f;
        view = CAMDRIVER_GetWorldMatrix__Fv();
        SmoothBlendVec(&self->matrix.forward, &view->forward, &state->forward, state->blend);
        Normalize(&self->matrix.forward);
        SmoothBlendVec(&self->matrix.pos, &view->pos, &state->pos, state->blend);
        BuildBasis(&self->matrix, &G_UpVector);
        if (state->blend >= 1.0f) {
            if (params->path != 0)
                self->mode = 2;
            else
                self->mode = 3;
        }
    } else if (self->mode == 2) {
        if (CutCam2_PathUpdate__FP4Moby(self)) {
            self->timer = params->holdTime;
            self->mode = 3;
        }
        if (params->target != 0)
            LookAt(&self->matrix, &params->target->matrix.pos, &G_UpVector);
    } else if (self->mode == 3) {
        self->timer -= dt;
        if (self->timer <= 0.0f)
            CutCam2_Finish__FP4Moby(self);
    }
}
