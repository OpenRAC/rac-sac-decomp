/* GCS_CAM_Update__Fv -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the camera of the giant Clank battle. It looks from its fixed eye point at the middle of the
 * field, at the depth of the point the player steers; the other two coordinates of that point move the
 * whole camera sideways and up, by about half as much. Then the offset and the origin go to the world,
 * and the sound listener is put a little behind the target. The retail code subtracts the middle of the
 * field from the point the player steers, also where it is zero.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX43 { VEC3 row[3]; VEC3 pos; } MATRIX43;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct GiantBattle {
    char pad_00000[0x44074];
    VEC3 aim;                       /* 0x44074 */
    char pad_44080[4];
    float viewX;                    /* 0x44084 */
    float viewY;                    /* 0x44088 */
} GiantBattle;

extern GiantBattle g_gcs;

/* the eye point of the camera */
extern const VEC3 D_L24_0025A900;

/* the matrices of the world and of the camera */
extern MATRIX43 D_L24_003A3078[2];

/* the target of the camera, before the world matrix */
extern VEC3 D_L24_003A2EEC;

extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern float sqrtf(float x);
extern int PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(unsigned int screen);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void GCSWORLD_SetCameraOffset__FPC8MATRIX43(const MATRIX43 *offset);
extern void GCSWORLD_SetCameraOrigin__FPC4VEC3(const VEC3 *origin);
extern void VEC_CopyMat__FP7MATRIX4PC8MATRIX43(MATRIX4 *out, const MATRIX43 *in);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC3 *out, float s, const VEC3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void SubtractScaled(VEC3 *v, const VEC3 *direction, float s)
{
    v->x -= direction->x * s;
    v->y -= direction->y * s;
    v->z -= direction->z * s;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    Scale(out, 1.0f / Length(v), v);
}

/* Makes the rows of a matrix that looks along a direction. */
static __inline__ void LookAlong(MATRIX43 *m, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&m->row[0], &m->row[1], forward);
    Set(&m->row[2], forward->x, forward->y, forward->z);
}

void GCS_CAM_Update__Fv(void)
{
    VEC3 origin;
    MATRIX43 offset;
    VEC3 delta;
    VEC3 forward;
    MATRIX4 listener;
    float x;
    float y;

    PAUSEMODE_RefreshSetPauseModeEntryScreen__FUi(39);
    x = (g_gcs.aim.x - 0.0f) * 0.5333333f;
    y = (g_gcs.aim.y - -2.0f) * 0.5f;
    g_gcs.viewX = x;
    g_gcs.viewY = y;
    Set(&origin, x, y, 0.0f);
    Set(&delta, -D_L24_0025A900.x, -D_L24_0025A900.y, g_gcs.aim.z - D_L24_0025A900.z);
    Normalize(&forward, &delta);
    LookAlong(&offset, &forward);
    Add(&offset.pos, &origin, &D_L24_0025A900);
    GCSWORLD_SetCameraOffset__FPC8MATRIX43(&offset);
    GCSWORLD_SetCameraOrigin__FPC4VEC3(&origin);
    VEC_CopyMat__FP7MATRIX4PC8MATRIX43(&listener, &D_L24_003A3078[1]);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&listener.pos, &D_L24_003A3078[0], &D_L24_003A2EEC);
    SubtractScaled(&listener.pos, &listener.at, 0.05f);
    g_update_listener_override = 1;
    g_update_listener_overrideMat = listener;
}
