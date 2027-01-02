/* CutCamera_Update__FP4Mobyf -- 3052 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a scripted cut camera: waits for the player to enter its trigger, blends
 * from the current view, then follows its curve and looks at its target.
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

typedef struct CurvePoint {
    char pad_00[0xC];
    float *speed;               /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int unk_00;
    CurvePoint *points;         /* 0x04 */
    char pad_08[0xC];
    unsigned short count;       /* 0x14 */
} Curve;

typedef struct CutCameraState {
    VEC3 forward;               /* 0x00 */
    VEC3 pos;                   /* 0x0C */
    float blendRate;            /* 0x18 */
    unsigned char needsInstall; /* 0x1C */
} CutCameraState;

struct Moby;

typedef struct CutCameraParams {
    float duration;             /* 0x00 */
    void *trigger;              /* 0x04 */
    Curve *curve;               /* 0x08 */
    struct Moby *target;        /* 0x0C */
    VEC4 velocity;              /* 0x10 */
    VEC4 lookVelocity;          /* 0x20 */
    VEC4 lookPos;               /* 0x30 */
    unsigned char lookIndex;    /* 0x40 */
    char pad_41;
    unsigned char followCurve;  /* 0x42 */
    char pad_43;
    unsigned char posIndex;     /* 0x44 */
    char pad_45[0xC];
    unsigned char lookDone;     /* 0x51 */
} CutCameraParams;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[5];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    CutCameraParams *params;    /* 0x54 */
    CutCameraState *state;      /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void CutCamera_Activate__FP4Moby(Moby *self);
extern void CutCamera_Finish__FP4Moby(Moby *self);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);
extern unsigned int CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(unsigned int port);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(
    VEC4 *pos, VEC3 *velocity, const Curve *curve, unsigned char *index, float speed, float smooth,
    int flag, VEC3 *dir, float *dist, int loop);
extern int GU_FollowCurveSmoothToEnd__FP4VEC4P4VEC3PC5CurvePUcfPbfbT1PfT7(
    VEC4 *pos, VEC3 *velocity, const Curve *curve, unsigned char *index, float speed, unsigned char *atEnd,
    float smooth, int flag, VEC3 *dir, float *dist, int loop);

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

void CutCamera_Update__FP4Mobyf(Moby *self, float unused)
{
    unsigned char mode = self->mode;
    CutCameraParams *params = self->params;
    CutCameraState *state = self->state;

    if (mode == 0) {
        void *trigger = params->trigger;

        if (trigger != 0 && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(trigger, GAMETARGET_GetTargetPos__Fv()))
            CutCamera_Activate__FP4Moby(self);
    } else if (mode == 1) {
        float dt;

        if (state->needsInstall) {
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
            state->needsInstall = 0;
        }
        if (self->phase == 1) {
            MATRIX4 *view;

            self->timer += state->blendRate;
            if (self->timer > 1.0f)
                self->timer = 1.0f;
            view = CAMDRIVER_GetWorldMatrix__Fv();
            SmoothBlendVec(&self->matrix.forward, &view->forward, &state->forward, self->timer);
            Normalize(&self->matrix.forward);
            SmoothBlendVec(&self->matrix.pos, &view->pos, &state->pos, self->timer);
            BuildBasis(&self->matrix, &G_UpVector);
            if (!(self->timer >= 1.0f))
                return;
            self->phase = 0;
        }
        dt = 1.0f / 25.0f;
        self->timer += dt;
        if (!params->followCurve && self->timer >= params->duration) {
            CutCamera_Finish__FP4Moby(self);
            return;
        }
        if (params->curve != 0) {
            Curve *curve = params->curve;
            float step = dt * 30.0f * 0.025f;
            float *pointSpeed = curve->points[params->posIndex].speed;
            float speed = step * (pointSpeed ? *pointSpeed : 10.0f);
            int done;
            unsigned char atEnd;

            done = GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(
                &self->matrix.pos, (VEC3 *)&params->velocity, curve, &params->posIndex, speed, 1.2f, 1, 0, 0, 1);
            atEnd = 0;
            if (!params->lookDone)
                GU_FollowCurveSmoothToEnd__FP4VEC4P4VEC3PC5CurvePUcfPbfbT1PfT7(
                    &params->lookPos, (VEC3 *)&params->lookVelocity, curve, &params->lookIndex, speed, &atEnd,
                    1.2f, 1, 0, 0, 1);
            if (params->lookIndex == curve->count - 1)
                params->lookDone = 1;
            if (params->followCurve && done) {
                CutCamera_Finish__FP4Moby(self);
                return;
            }
            LookAt(&self->matrix, &params->lookPos, &G_UpVector);
        }
        if (params->target != 0)
            LookAt(&self->matrix, &params->target->matrix.pos, &G_UpVector);
    } else if (mode == 2) {
        if (CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(2))
            CutCamera_Finish__FP4Moby(self);
    }
}
