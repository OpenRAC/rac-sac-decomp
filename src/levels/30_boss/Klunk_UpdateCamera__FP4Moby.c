/* Klunk_UpdateCamera__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frames Klunk from close by as the secondary camera target, unless the boss fight is
 * using its gadgetbot camera.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct KlunkParams {
    char pad_00[0x38];
    struct Moby *controller;        /* 0x38 */
} KlunkParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    KlunkParams *params;            /* 0x54 */
} Moby;

extern int FinalBossFightController_UseGadetbotCamera__FP4Moby(Moby *controller);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time,
                                                          int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time,
                                                        int blend);
extern float CAMERA_GetFov__Fv(void);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC3 *target, float weight, float fov,
                                                      int snap);
extern void CAMDRIVER_SetTargetJoyInputs__Fff(float x, float y);
extern void CAMDRIVER_DisableCenterControl__Fv(void);
extern void CAMDRIVER_EnableControl__Fb(int enable);

void Klunk_UpdateCamera__FP4Moby(Moby *self)
{
    if (!FinalBossFightController_UseGadetbotCamera__FP4Moby(self->params->controller)) {
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(5.0f, 10, 1.0f, 2);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(1.14f, 10, 1.0f, 2);
        CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(&self->pos, 1.0f, -CAMERA_GetFov__Fv(), 0);
        CAMDRIVER_SetTargetJoyInputs__Fff(0.0f, 0.0f);
        CAMDRIVER_DisableCenterControl__Fv();
        CAMDRIVER_EnableControl__Fb(0);
    }
}
