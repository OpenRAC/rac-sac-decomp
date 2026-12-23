/* ClankVehicle_UpdateCamera__FP4Moby -- 1080 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drives the camera behind Clank's vehicle. In a tunnel the camera target follows the tunnel with a
 * spring; after a tunnel the spring runs on until the target has caught up with the vehicle.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct VehicleCameraConfig {
    float distance;                 /* 0x00 */
    float height;                   /* 0x04 */
    float lookUp;                   /* 0x08 */
    float tunnelDistance;           /* 0x0C */
    float tunnelHeight;             /* 0x10 */
    float tunnelLookUp;             /* 0x14 */
    float targetOffset;             /* 0x18 */
    float stiffness;                /* 0x1C */
    float damping;                  /* 0x20 */
    float snapDistanceSq;           /* 0x24 */
    float azimuthTime;              /* 0x28 */
} VehicleCameraConfig;

typedef struct ClankVehicleConfig {
    char pad_00[0x50];
    VehicleCameraConfig camera;     /* 0x50 */
} ClankVehicleConfig;

typedef struct ClankVehicleVars {
    char pad_00[0x74];
    int flags;                      /* 0x74 */
    VEC3 cameraTarget;              /* 0x78 */
    float cameraSpeed;              /* 0x84 */
    char pad_88[0x64];
    const ClankVehicleConfig *config; /* 0xEC */
} ClankVehicleVars;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    ClankVehicleVars *state;        /* 0x58 */
} Moby;

extern float sqrtf(float x);
extern void PLAYER_SetUserCam__Fb(int on);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_DisableStrafeLockMode__Fv(void);
extern int VehicleTunnel_IsActive__Fv(void);
extern void VehicleTunnel_GetCameraTargetPos__FP4VEC3PC4VEC3T0(VEC3 *target, const VEC3 *pos, VEC3 *direction);
extern void VehicleSection_ClampCameraPosition__FP4VEC3(VEC3 *pos);
extern void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(const VEC3 *direction, int camera,
    float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *pos, int flag, float time, void *instance);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float DistanceSq(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

/* Pulls a point toward its target with a damped spring. */
static __inline__ void SpringToward(VEC3 *pos, float *speed, const VEC3 *target, float stiffness, float damping)
{
    float targetX = target->x;
    float targetY = target->y;
    float targetZ = target->z;
    float x = pos->x - targetX;
    float y = pos->y - targetY;
    float z = pos->z - targetZ;
    float length = sqrtf(x * x + y * y + z * z);
    float newSpeed = (*speed + length * stiffness) * damping;
    float newLength = newSpeed + length * damping;

    *speed = newSpeed - newLength * stiffness;
    if (newLength <= 0.0f) {
        *speed = 0.0f;
        pos->x = targetX;
        pos->y = targetY;
        pos->z = targetZ;
    } else {
        float scale = newLength / length;

        pos->x = targetX + x * scale;
        pos->y = targetY + y * scale;
        pos->z = targetZ + z * scale;
    }
}

void ClankVehicle_UpdateCamera__FP4Moby(Moby *self)
{
    ClankVehicleVars *vars = self->state;
    const VehicleCameraConfig *camera;
    VEC3 target;

    PLAYER_SetUserCam__Fb(1);
    CAMDRIVER_SetCollision__FbN20(0, 1, 1);
    CAMDRIVER_EnableControl__Fb(0);
    CAMDRIVER_DisableStrafeLockMode__Fv();
    camera = &vars->config->camera;
    AddScaled(&target, (const VEC3 *)&self->pos, (const VEC3 *)&self->forward, camera->targetOffset);
    if (VehicleTunnel_IsActive__Fv()) {
        VEC3 tunnelTarget;
        VEC3 direction;

        VehicleTunnel_GetCameraTargetPos__FP4VEC3PC4VEC3T0(&tunnelTarget, (const VEC3 *)&self->pos, &direction);
        tunnelTarget.y += camera->targetOffset;
        SpringToward(&vars->cameraTarget, &vars->cameraSpeed, &tunnelTarget, camera->stiffness, camera->damping);
        CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(&direction, 10, camera->azimuthTime, 0);
        CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(camera->tunnelLookUp, 10, 1.0f, 2);
        vars->flags |= 4;
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(camera->tunnelDistance, 10, 1.0f, 2);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(camera->tunnelHeight, 10, 1.0f, 2);
    } else {
        VehicleSection_ClampCameraPosition__FP4VEC3(&target);
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(camera->distance, 10, 1.0f, 2);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(camera->height, 10, 1.0f, 2);
        CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(camera->lookUp, 10, 1.0f, 2);
        if (vars->flags & 4) {
            SpringToward(&vars->cameraTarget, &vars->cameraSpeed, &target, camera->stiffness, camera->damping);
            if (DistanceSq(&vars->cameraTarget, &target) <= camera->snapDistanceSq) {
                vars->flags &= ~4;
                vars->cameraSpeed = 0.0f;
            }
        } else {
            Copy(&vars->cameraTarget, &target);
        }
    }
    CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&vars->cameraTarget, 0, 0.0f, 0);
}
