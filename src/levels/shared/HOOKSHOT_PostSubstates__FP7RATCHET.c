/* HOOKSHOT_PostSubstates__FP7RATCHET -- 1652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Eases the player's facing and up directions to their targets, builds the
 * player's matrix from them and copies it to the moby. When both directions are
 * nearly parallel the right vector drifts to that of the camera.
 * There the camera's vector is first copied to the local right vector, whose
 * stored x and y the blend then overwrites, as in the retail code.
 * The w component of the right vector is set but never read.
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
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct EasedDirection {
    VEC4 value;                 /* 0x00 */
    VEC4 target;                /* 0x10 */
    VEC4 speed;                 /* 0x20 */
} EasedDirection;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
} Moby;

typedef struct Ratchet {
    MATRIX4 matrix;             /* 0x000 */
    char pad_040[0xF8 - 0x40];
    EasedDirection facing;      /* 0x0F8 */
    char pad_128[0x1EC - 0x128];
    EasedDirection up;          /* 0x1EC */
    char pad_21C[0x260 - 0x21C];
    Moby *moby;                 /* 0x260 */
} Ratchet;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern float sqrtf(float x);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern void GU_AccelDescel2__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Lerp(VEC4 *out, const VEC4 *a, const VEC4 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-7f) {
        return;
    }
    scale = 1.0f / sqrtf(lengthSq);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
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

void HOOKSHOT_PostSubstates__FP7RATCHET(Ratchet *self)
{
    EasedDirection *up;
    VEC4 right;

    GU_AccelDescel2__FPffT0fff(&self->facing.value.x, self->facing.target.x, &self->facing.speed.x, 0.02f, 0.2f, 10000.0f);
    GU_AccelDescel2__FPffT0fff(&self->facing.value.y, self->facing.target.y, &self->facing.speed.y, 0.02f, 0.2f, 10000.0f);
    GU_AccelDescel2__FPffT0fff(&self->facing.value.z, self->facing.target.z, &self->facing.speed.z, 0.02f, 0.2f, 10000.0f);
    self->facing.value.w = 0.0f;
    Normalize(&self->facing.value);
    up = &self->up;
    GU_AccelDescel__FPffT0fff(&up->value.x, up->target.x, &up->speed.x, 0.1f, 0.2f, 10000.0f);
    GU_AccelDescel__FPffT0fff(&up->value.y, up->target.y, &up->speed.y, 0.1f, 0.2f, 10000.0f);
    GU_AccelDescel__FPffT0fff(&up->value.z, up->target.z, &up->speed.z, 0.1f, 0.2f, 10000.0f);
    Normalize(&up->value);
    up->value.w = 0.0f;
    if (__builtin_fabsf(Dot(&self->up.value, &self->facing.value)) > 0.8f) {
        Copy(&right, &GetCameraMatrix()->right);
        Lerp(&right, &self->matrix.right, &right, 0.05f);
    } else {
        Cross(&right, &self->up.value, &self->facing.value);
        Normalize(&right);
    }
    right.w = 0.0f;
    Copy(&self->matrix.up, &up->value);
    Cross(&self->matrix.forward, &right, &self->matrix.up);
    Normalize(&self->matrix.forward);
    Cross(&self->matrix.right, &self->matrix.up, &self->matrix.forward);
    Normalize(&self->matrix.right);
    CopyMatrix(&self->moby->matrix, &self->matrix);
}
