/* SetCamera_Update__FP4Mobyf -- 896 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the target is in the trigger, drives the camera to the properties set for the
 * place, one by one, and can put the listener at the player. Leaving it hands over to the
 * linked camera setter.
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

typedef struct SetCameraParams SetCameraParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    SetCameraParams *params;        /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;             /* 0x64 */
} Moby;

struct SetCameraParams {
    char pad_00[4];
    unsigned char instant;          /* 0x04 */
    unsigned char smooth;           /* 0x05 */
    unsigned char setNear;          /* 0x06 */
    unsigned char listenAtPlayer;   /* 0x07 */
    float lookUp;                   /* 0x08 */
    float distance;                 /* 0x0C */
    float height;                   /* 0x10 */
    float elevation;                /* 0x14 */
    float azimuth;                  /* 0x18 */
    Moby *link;                     /* 0x1C */
    unsigned char setAzimuth;       /* 0x20 */
    unsigned char setLookUp;        /* 0x21 */
    unsigned char setDistance;      /* 0x22 */
    unsigned char setHeight;        /* 0x23 */
    unsigned char setElevation;     /* 0x24 */
    unsigned char enabled;          /* 0x25 */
    unsigned char once;             /* 0x26 */
    unsigned char used;             /* 0x27 */
    float time;                     /* 0x28 */
    int camera;                     /* 0x2C */
    char pad_30[0xC];
    float nearDepth;                /* 0x3C */
};

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x00 */
} PLAYER;

/* The flag of a setter that has moved the listener. */
#define MOBY_LISTENER_MOVED 0x200000

extern PLAYER *g_pActivePlayer;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;

extern int SetCamera_ShouldActivate__FP4Moby(Moby *self);
extern float CAMERA_GetFarDepth__Fv(void);
extern void CAMERA_SetNearFarDepth__Fff(float nearDepth, float farDepth);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int camera, float time, int blend);
extern void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float elevation, int camera, float time, int blend);
extern void CAMDRIVER_DisableCenterControl__Fv(void);
extern void CAMDRIVER_SetTargetJoyInputs__Fff(float x, float y);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetActiveCam__Fb(int active);

static __inline__ void OverrideListener(const MATRIX4 *matrix)
{
    g_update_listener_override = 1;
    g_update_listener_overrideMat = *matrix;
}

void SetCamera_Update__FP4Mobyf(Moby *self, float dt)
{
    SetCameraParams *params = self->params;

    if (!params->enabled)
        return;
    if (self->mode == 1) {
        int blend;

        if (!SetCamera_ShouldActivate__FP4Moby(self)) {
            self->mode = 0;
            if (params->link != 0)
                params->link->params->enabled = 1;
        }
        if (params->setNear)
            CAMERA_SetNearFarDepth__Fff(params->nearDepth, CAMERA_GetFarDepth__Fv());
        blend = params->smooth ? 3 : 0;
        if (params->setLookUp) {
            if (params->instant || params->time <= 0.0f)
                CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(params->lookUp, params->camera, 1.0f, 2);
            else
                CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(params->lookUp, params->camera, params->time, blend);
        }
        if (params->setDistance) {
            if (params->instant || params->time <= 0.0f)
                CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(params->distance, params->camera, 1.0f, 2);
            else
                CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(params->distance, params->camera, params->time, blend);
        }
        if (params->setHeight) {
            if (params->instant || params->time <= 0.0f)
                CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(params->height, params->camera, 1.0f, 2);
            else
                CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(params->height, params->camera, params->time, blend);
        }
        if (params->setAzimuth) {
            CAMDRIVER_DisableCenterControl__Fv();
            CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(params->azimuth, params->camera,
                                                         params->time * 0.25f, blend);
            CAMDRIVER_SetTargetJoyInputs__Fff(0.0f, 0.0f);
            CAMDRIVER_EnableControl__Fb(0);
            CAMDRIVER_SetActiveCam__Fb(0);
        }
        if (params->setElevation) {
            if (params->instant || params->time <= 0.0f)
                CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(params->elevation, params->camera, 1.0f, 2);
            else
                CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(params->elevation, params->camera, params->time, blend);
        }
        if (params->listenAtPlayer) {
            OverrideListener(&g_pActivePlayer->matrix);
            self->flags |= MOBY_LISTENER_MOVED;
        }
    } else {
        if (self->flags & MOBY_LISTENER_MOVED) {
            g_update_listener_override = 0;
            self->flags &= ~MOBY_LISTENER_MOVED;
        }
        if ((!params->once || !params->used) && SetCamera_ShouldActivate__FP4Moby(self)) {
            if (params->link != 0)
                params->link->params->enabled = 0;
            self->mode = 1;
            params->used = 1;
        }
    }
}
