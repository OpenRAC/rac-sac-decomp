/* HoloMonocleMark_Update__FP4Mobyf -- 984 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the mark so that it faces away from the camera on the horizontal
 * plane and lets it sway: the sway angle eases between its two limits and
 * turns the up vector around the facing direction.
 * The retail code tests the sign of the angle again after each limit, although
 * the limit already decides it, and adds the height to the squared length
 * without squaring it; both are kept.
 * The w component of a local vector is stored and not read, as in the retail code.
 */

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

typedef struct MarkState {
    char pad_00[0x18];
    float angle;                /* 0x18 */
    float rate;                 /* 0x1C */
    float direction;            /* 0x20 */
} MarkState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x18];
    MarkState *state;           /* 0x58 */
} Moby;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const VEC4 G_UpVector;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC4 *out, const VEC4 *v, VEC4 *axis, float angle);

static __inline__ const MATRIX4 *GetCamera(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Scale(VEC4 *v, float s)
{
    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Scales a direction on the ground to length one, unless it is too short.
 * The height is always zero here, so it is added without being squared. */
static __inline__ int NormalizeFlat(VEC4 *v)
{
    float len2 = v->x * v->x + v->y + v->z * v->z;
    int valid;

    if (!(len2 < 9.5367431640625e-07f)) {
        float len = sqrtf(len2);

        Scale(v, 1.0f / len);
        valid = 1;
    } else {
        valid = 0;
    }
    return valid;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds a matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC4 *up)
{
    Copy(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

/* The sway speed for a normalized angle, eased between slow and fast. */
static __inline__ float EaseRate(float t)
{
    float t2;

    if (t <= 0.0001f) {
        return 0.02f;
    }
    if (t >= 0.999f) {
        return 0.06f;
    }
    t2 = t * t;
    return (t2 * -2.0f * t + t2 * 3.0f) * 0.04f + 0.02f;
}

void HoloMonocleMark_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    MarkState *state = self->state;
    const MATRIX4 *camera = GetCamera();
    VEC4 direction;
    VEC4 up;
    unsigned char valid;

    if (camera == 0) {
        return;
    }
    direction.x = -camera->forward.x;
    direction.z = -camera->forward.z;
    direction.y = 0.0f;
    direction.w = 0.0f;
    valid = NormalizeFlat(&direction);
    if (!valid) {
        return;
    }
    state->rate = EaseRate(fabsf(state->angle * 4.0f));
    state->angle += state->rate * state->direction;
    if (state->angle >= 0.25f && state->angle > 0.0f) {
        state->direction = -1.0f;
    } else if (state->angle <= -0.25f && state->angle < 0.0f) {
        state->direction = 1.0f;
    }
    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&up, &G_UpVector, &direction, state->angle);
    up.w = 0.0f;
    BuildBasis(&self->matrix, &direction, &up);
}
