/* ZillaBot_UpdateCamera__FP4Moby -- 1572 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drives the camera of the giant boss: in mode 0 it looks at the boss from a
 * point fixed to its body while the view rises, afterwards it sets the height, look-up
 * and distance of the follow camera for the current mode.
 * The w component of the look-at point is copied and never read.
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

typedef struct ZillaBotState {
    char pad_000[0x19D];
    unsigned char unk_19D; /* 0x19D */
    char pad_19E[0x2];
    unsigned char cameraPushed; /* 0x1A0 */
    char pad_1A1[0xE];
    unsigned char unk_1AF; /* 0x1AF */
} ZillaBotState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    ZillaBotState *state; /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern MATRIX4 D_L05_00337510;
extern const VEC3 D_L05_00238E50;

extern float sqrtf(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern float CAMERA_GetDefaultFov__Fv(void);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int priority, float weight, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int priority, float weight, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int priority, float weight, int blend);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC3 *target, float weight, float fov, int snap);

/* Makes a matrix the override of the listener. */
static __inline__ void OverrideListener(const MATRIX4 *matrix)
{
    g_update_listener_override = 1;
    g_update_listener_overrideMat = *matrix;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* Moves a point along an axis. */
static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Smooth step between two values. */
static __inline__ float EaseInOut(const float *from, const float *to, float t)
{
    if (t <= 0.0001f) {
        return *from;
    }
    if (t >= 0.999f) {
        return *to;
    }
    return (-2.0f * (t * t) * t + 3.0f * (t * t)) * (*to - *from) + *from;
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

void ZillaBot_UpdateCamera__FP4Moby(Moby *self)
{
    ZillaBotState *state = self->state;

    if (self->mode == 0) {
        if (!state->cameraPushed) {
            CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &D_L05_00337510);
            state->cameraPushed = 1;
        } else {
            VEC4 target;
            float from = 1.5f;
            float to = 6.0f;
            float height;

            OverrideListener(&D_L05_00337510);
            state->unk_1AF = 1;
            height = EaseInOut(&from, &to, MOBY_GetMobyAnimTime__FPC4Moby(self) * (1.0f / 3.0f));
            AddScaled(&D_L05_00337510.pos, &self->matrix.pos, &self->matrix.up, D_L05_00238E50.y);
            AddScaled(&D_L05_00337510.pos, &D_L05_00337510.pos, &self->matrix.forward, D_L05_00238E50.z);
            Copy4(&target, &self->matrix.pos);
            target.y += height;
            LookAt(&D_L05_00337510, &target, &G_UpVector);
        }
    } else if (self->mode == 7 || self->mode == 8) {
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(6.5f, 10000, 0.1f, 2);
        CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(2.5f, 10000, 0.3f, 2);
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(18.0f, 10000, 0.3f, 2);
    } else if (self->mode == 14) {
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(15.0f, 10000, 0.1f, 2);
        CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(5.0f, 10000, 0.3f, 2);
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(30.0f, 10000, 0.3f, 2);
    } else {
        CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(
            (const VEC3 *)&self->matrix.pos, 10.0f, -CAMERA_GetDefaultFov__Fv(), 0);
        if (state->unk_19D) {
            CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(9.0f, 10000, 15.0f * (1.0f / 50.0f), 0);
            CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(4.0f, 10000, 15.0f * (1.0f / 50.0f), 0);
            CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(24.0f, 10000, 15.0f * (1.0f / 50.0f), 0);
        } else {
            CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(6.5f, 10000, 15.0f * (1.0f / 50.0f), 0);
            CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(2.5f, 10000, 15.0f * (1.0f / 50.0f), 0);
            CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(18.0f, 10000, 15.0f * (1.0f / 50.0f), 0);
        }
    }
}
