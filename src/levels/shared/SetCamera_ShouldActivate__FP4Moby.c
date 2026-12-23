/* SetCamera_ShouldActivate__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Whether the camera target is inside the trigger while the camera looks in the wanted
 * direction. The range of azimuths may wrap around.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

struct Trigger;

typedef struct SetCameraParams {
    struct Trigger *trigger;        /* 0x00 */
    char pad_04[0x30];
    float azimuthMin;               /* 0x34 */
    float azimuthMax;               /* 0x38 */
} SetCameraParams;

typedef struct Moby {
    char pad_00[0x54];
    SetCameraParams *params;        /* 0x54 */
} Moby;

extern void GAMETARGET_GetTargetPos__FP4VEC3(VEC3 *position);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger,
                                                        const VEC3 *point);
extern float CAMDRIVER_GetAzimuth__Fv(void);

int SetCamera_ShouldActivate__FP4Moby(Moby *self)
{
    SetCameraParams *params = self->params;
    VEC3 position;
    float azimuth;

    GAMETARGET_GetTargetPos__FP4VEC3(&position);
    if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &position))
        return 0;
    azimuth = CAMDRIVER_GetAzimuth__Fv();
    if (params->azimuthMin < params->azimuthMax) {
        return azimuth >= params->azimuthMin && azimuth <= params->azimuthMax;
    } else {
        return azimuth >= params->azimuthMin || azimuth <= params->azimuthMax;
    }
}
