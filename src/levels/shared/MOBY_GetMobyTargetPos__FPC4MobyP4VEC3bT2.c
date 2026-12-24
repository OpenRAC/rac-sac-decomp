/* MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2 -- 572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the point of a moby to aim at: its position raised by the height of
 * its form, or by half its up vector when asked. On request the point is also
 * moved towards the camera by the radius of the form. The retail code tests
 * the camera update flag twice, once for the null check and once for the value.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0807B0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0x28];
    float targetHeight;      /* 0x28 */
    float targetRadius;      /* 0x2C */
    char pad_30[4];
} MobyForm;

typedef struct {
    char pad_00[4];
    MobyForm *forms;         /* 0x04 */
    char pad_08[0x40];
    unsigned char formCount; /* 0x48 */
} MobyType;

typedef struct {
    char pad_00[0x14];
    float upY;               /* 0x14 */
    char pad_18[0x18];
    VEC3 pos;                /* 0x30 */
    char pad_3C[4];
    MobyType *type;          /* 0x40 */
    unsigned char form;      /* 0x44 */
} Moby;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                /* 0x30 */
    float unk_3C;
} MATRIX4;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern float sqrtf(float x);
extern void MOBY_GetMobyPos__FPC4MobyP4VEC3(const Moby *moby, VEC3 *out);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ MobyForm *CurrentForm(const Moby *moby)
{
    return (MobyForm *)(moby->form * sizeof(MobyForm) + (int)moby->type->forms);
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float k)
{
    out->x += v->x * k;
    out->y += v->y * k;
    out->z += v->z * k;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq;
    float inv;

    lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lengthSq < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(lengthSq);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int towardsCamera, int useDefaultHeight)
{
    VEC3 cameraPos;
    VEC3 dir;
    const MATRIX4 *camera;
    float height;
    float up;
    float radius;

    MOBY_GetMobyPos__FPC4MobyP4VEC3(moby, out);
    if (moby->type->formCount == 0) {
        return;
    }
    height = CurrentForm(moby)->targetHeight;
    up = moby->upY;
    if (height != 0.0f) {
        out->y += height * up;
    } else if (useDefaultHeight) {
        out->y += up * 0.5f;
    }
    if (!towardsCamera) {
        return;
    }
    camera = GetCameraMatrix() != 0 ? GetCameraMatrix() : &g_identityMatrix;
    Copy(&cameraPos, &camera->pos);
    Sub(&dir, &cameraPos, &moby->pos);
    Normalize(&dir);
    radius = CurrentForm(moby)->targetRadius != 0.0f ? CurrentForm(moby)->targetRadius : 1.0f;
    AddScaled(out, &dir, radius);
}
