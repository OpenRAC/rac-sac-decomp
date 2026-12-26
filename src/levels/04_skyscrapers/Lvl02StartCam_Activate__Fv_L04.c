/* Lvl02StartCam_Activate__Fv -- 636 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the start camera at its fixed position, turns it upright towards its fixed
 * target and makes it the current camera matrix.
 *
 * Adapted from rac-sac-decomp src/levels/02_timing/Lvl01Timing06_Update__FP4Mobyf.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

extern const VEC3 G_UpVector;
extern const VEC3 D_L04_002CD7B8;
extern const VEC3 D_L04_002CD7C8;
extern MATRIX4 D_L04_003D3280;

extern float sqrtf(float x);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy3(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.53674316e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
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
static __inline__ void LookAt(MATRIX4 *m, const VEC3 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, (const VEC3 *)&m->pos);
    Normalize(&m->forward);
    BuildBasis(m, &m->forward, up);
}

void Lvl02StartCam_Activate__Fv(void)
{
    Copy3(&D_L04_003D3280.pos, &D_L04_002CD7B8);
    LookAt(&D_L04_003D3280, &D_L04_002CD7C8, &G_UpVector);
    CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
        0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &D_L04_003D3280);
}
