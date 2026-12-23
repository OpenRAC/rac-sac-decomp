/* CAMERA_GetTanHalfFovX__Fv -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the tangent of half the horizontal field of view. The function behind it
 * updates a camera system during a transition: it blends the matrix of the new camera
 * with the saved position and rotation, and hands over when the time is up.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct QUAT {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} QUAT;

typedef struct MATRIX4 {
    float row[3][4];            /* 0x00 */
    VEC3 pos;                   /* 0x30 */
    float posW;                 /* 0x3C */
} MATRIX4;

typedef MATRIX4 *(*CameraUpdateFunc)(float *fovX, float *fovY, int id, void *arg);

typedef struct CameraBlend {
    MATRIX4 matrix;             /* 0x00 */
    float time;                 /* 0x40 */
    float step;                 /* 0x44 */
    CameraUpdateFunc update;    /* 0x48 */
    void *arg;                  /* 0x4C */
    VEC3 pos;                   /* 0x50 */
    QUAT rotation;              /* 0x5C */
} CameraBlend;

extern float D_FE_0013F64C;

extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, CameraUpdateFunc update, void *arg);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX4(QUAT *q, const MATRIX4 *m);
extern void Quat_Slerp__FP4QUATPC4QUATT1f(QUAT *out, const QUAT *a, const QUAT *b, float t);
extern void Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(MATRIX4 *m, const QUAT *q);

static __inline__ void InitQuat(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

static __inline__ void LerpVec3(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    float s = 1.0f - t;

    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

float CAMERA_GetTanHalfFovX__Fv(void)
{
    return D_FE_0013F64C;
}

MATRIX4 *func_FE_0068C8(float *fovX, float *fovY, int id, CameraBlend *blend)
{
    float startX = *fovX;
    float startY = *fovY;
    MATRIX4 *target = blend->update(&startX, &startY, id, blend->arg);
    float t;
    QUAT from;
    QUAT rotation;

    if (target == 0 || blend->time <= 0.0f) {
        CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(id, blend->update, blend->arg);
        return target;
    }
    if (blend->time < 0.5f)
        t = 2.0f * blend->time * blend->time;
    else
        t = 1.0f - 2.0f * (1.0f - blend->time) * (1.0f - blend->time);
    InitQuat(&from);
    InitQuat(&rotation);
    Quat_ConvertFromMatrix__FP4QUATPC7MATRIX4(&from, target);
    Quat_Slerp__FP4QUATPC4QUATT1f(&rotation, &from, &blend->rotation, t);
    Quat_ConvertToMatrix__FP7MATRIX4PC4QUAT(&blend->matrix, &rotation);
    LerpVec3(&blend->matrix.pos, &target->pos, &blend->pos, t);
    *fovX = (*fovX - startX) * t + startX;
    *fovY = (*fovY - startY) * t + startY;
    blend->time += blend->step;
    return &blend->matrix;
}
