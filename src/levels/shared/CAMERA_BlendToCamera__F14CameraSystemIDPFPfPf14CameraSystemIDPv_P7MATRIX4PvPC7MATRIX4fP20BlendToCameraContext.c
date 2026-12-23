/* CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a blend from a given matrix to the camera of an update callback; the
 * context keeps the start pose while the blend runs.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct QUAT {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} QUAT;

typedef MATRIX4 *(*CameraUpdateFn)(float *fov, float *lastFov, int id, void *arg);

typedef struct BlendToCameraContext {
    MATRIX4 matrix;                 /* 0x00 */
    float remaining;                /* 0x40 */
    float duration;                 /* 0x44 */
    CameraUpdateFn update;          /* 0x48 */
    void *arg;                      /* 0x4C */
    VEC3 startPos;                  /* 0x50 */
    QUAT startRotation;             /* 0x5C */
} BlendToCameraContext;

extern const MATRIX4 g_identityMatrix;
extern MATRIX4 *D_FE_000068C8(float *fov, float *lastFov, int id, void *arg);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX4(QUAT *q, const MATRIX4 *m);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, CameraUpdateFn fn, void *arg);

static __inline__ void CopyPosition(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int id, CameraUpdateFn update, void *arg, const MATRIX4 *from, float duration,
    BlendToCameraContext *context)
{
    MATRIX4 start;

    if (from == 0)
        from = &g_identityMatrix;
    start = *from;
    context->matrix = start;
    context->remaining = 1.0f;
    context->duration = duration;
    context->update = update;
    context->arg = arg;
    CopyPosition(&context->startPos, &start.row[3]);
    Quat_ConvertFromMatrix__FP4QUATPC7MATRIX4(&context->startRotation, &start);
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(id, D_FE_000068C8, context);
}
