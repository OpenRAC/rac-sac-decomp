/* HighStakesGB_UpdateEntryCam__Fv -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the entry camera: first it hands the camera back to the driver and sets
 * the focus point, then it keeps that point as secondary target while the player is
 * far from it, and at last it sets the distance, height and look-up of the arena.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int D_L15_00259870;
extern float D_L15_00259864;
extern float D_L15_00259868;
extern float D_L15_00259878;
extern VEC3 D_L15_0039BB78;

extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void HighStakesGB_FocusCam__FP4VEC3(VEC3 *position);
extern float CAMERA_GetFov__Fv(void);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC3 *target, float weight, float fov, int snap);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);

static __inline__ void Sub(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

void HighStakesGB_UpdateEntryCam__Fv(void)
{
    if (D_L15_00259870 != 0)
        D_L15_00259870--;

    if (D_L15_00259864 >= 0.0f) {
        D_L15_00259864 -= 1.0f;
        if (D_L15_00259864 == 0.0f) {
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
            HighStakesGB_FocusCam__FP4VEC3(&D_L15_0039BB78);
        }
    } else if (D_L15_00259868 >= 0.0f) {
        VEC3 offset;

        Sub(&offset, &D_L15_0039BB78, &g_pActivePlayer->pos);
        if (LengthSquared(&offset) > D_L15_00259878)
            CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(&D_L15_0039BB78, 0.0f, -CAMERA_GetFov__Fv(), 0);
        D_L15_00259868 -= 1.0f;
    } else {
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(5.5f, 10, 1.0f, 2);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(1.6f, 10, 1.0f, 2);
        CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.45f, 10, 1.0f, 2);
    }
}
