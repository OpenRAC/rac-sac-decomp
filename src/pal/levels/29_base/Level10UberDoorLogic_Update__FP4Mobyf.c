/* Level10UberDoorLogic_Update__FP4Mobyf -- 968 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the door logic while the player is in its area: locks the door when one of
 * its conditions is met, keeps Clank out of the closing door and unlocks it again,
 * showing the door through a camera blend first.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

struct Trigger;

typedef struct Level10UberDoorLogicParams {
    Moby *lockSwitch;               /* 0x00, closes the door once it is on */
    Moby *enemy;                    /* 0x04 */
    Moby *guns;                     /* 0x08 */
    Moby *gasTrap;                  /* 0x0C */
    const struct Trigger *lockArea; /* 0x10 */
    unsigned char watchTubeLeak;    /* 0x14 */
    char pad_15[3];
    const struct Trigger *area;     /* 0x18 */
    Moby *door;                     /* 0x1C */
    Moby *camera;                   /* 0x20, its place is where the camera goes */
} Level10UberDoorLogicParams;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 position;                  /* 0x30 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

typedef MATRIX4 *(*CameraUpdate)(float *a, float *b, int system, void *context);

struct BlendToCameraContext;

extern ActivePlayer g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern char D_L29_003C4320[];       /* camera blend context */

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger,
                                                        const VEC4 *point);
extern void Level10UberDoorLogic_Lock__FP4Moby(Moby *self);
extern void Level10UberDoorLogic_Unlock__FP4Moby(Moby *self);
extern void Level10UberDoorLogic_KeepClankOutOfClosingDoor__FP4Moby(Moby *self);
extern int Level10UberDoorLogic_CheckGunsKilled__FP4Moby(Moby *self);
extern int GasTrapController_IsTripped__FP4Moby(Moby *trap);
extern int TubeLeak_IsBursting__Fv(void);
extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b,
                                                                           int system,
                                                                           void *context);
extern MATRIX4 *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int system,
                                                                  void *context);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int system, CameraUpdate update, void *context, const MATRIX4 *from, float rate,
    struct BlendToCameraContext *blend);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void OverrideListener(const MATRIX4 *matrix)
{
    g_update_listener_override = 1;
    g_update_listener_overrideMat = *matrix;
}

static __inline__ int IsPlayerInside(const struct Trigger *trigger)
{
    return TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(trigger, &g_pActivePlayer.player->position);
}

/* Both the enemy and the guns are gone. */
static __inline__ int IsCleared(const Level10UberDoorLogicParams *params)
{
    return params->enemy == 0 && params->guns == 0;
}

/* Whether the enemy or the guns are still there. */
static __inline__ int HasOpponents(const Level10UberDoorLogicParams *params)
{
    return params->enemy != 0 || params->guns != 0;
}

static __inline__ void WaitForDoor(Moby *self)
{
    Level10UberDoorLogicParams *params = self->params;

    Level10UberDoorLogic_KeepClankOutOfClosingDoor__FP4Moby(self);
    if (params->door->mode == 5)
        self->flags |= 0x10;
}

void Level10UberDoorLogic_Update__FP4Mobyf(Moby *self, float step)
{
    Level10UberDoorLogicParams *params = self->params;
    const struct Trigger *doorArea = self->state;
    int showDoor;

    if (!IsPlayerInside(params->area))
        return;
    switch (self->phase) {
    case 0:
        if (IsPlayerInside(doorArea))
            break;
        if (params->lockSwitch != 0 && params->lockSwitch->mode == 1) {
            Level10UberDoorLogic_Lock__FP4Moby(self);
            self->phase = 1;
            params->lockSwitch = 0;
        } else if (params->gasTrap != 0 && GasTrapController_IsTripped__FP4Moby(params->gasTrap)) {
            self->phase = 2;
            Level10UberDoorLogic_Lock__FP4Moby(self);
        } else if (params->watchTubeLeak && TubeLeak_IsBursting__Fv()) {
            self->phase = 3;
            Level10UberDoorLogic_Lock__FP4Moby(self);
        } else if (params->lockArea != 0 && IsPlayerInside(params->lockArea)) {
            self->phase = 3;
            Level10UberDoorLogic_Lock__FP4Moby(self);
        }
        break;
    case 1:
        Level10UberDoorLogic_KeepClankOutOfClosingDoor__FP4Moby(self);
        showDoor = HasOpponents(params);
        if (params->enemy != 0 && !(params->enemy->flags & 1))
            params->enemy = 0;
        if (params->guns != 0 && Level10UberDoorLogic_CheckGunsKilled__FP4Moby(self))
            params->guns = 0;
        if (IsCleared(params)) {
            Level10UberDoorLogic_Unlock__FP4Moby(self);
            if (params->camera != 0) {
                const MATRIX4 *from;

                OverrideListener(GetCameraMatrix());
                if (showDoor) {
                    from = GetCameraMatrix();
                    CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                        0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv,
                        params->camera, from, -1.0f / (0.5f * 25.0f),
                        (struct BlendToCameraContext *)D_L29_003C4320);
                } else if (self->timer >= 1.25f) {
                    self->phase = 0;
                    from = GetCameraMatrix();
                    CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                        0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, from, -1.0f / (0.5f * 25.0f),
                        (struct BlendToCameraContext *)D_L29_003C4320);
                    g_update_listener_override = 0;
                }
                self->timer += 1.0f / 25.0f;
            } else {
                self->phase = 0;
            }
        }
        break;
    case 2:
        Level10UberDoorLogic_KeepClankOutOfClosingDoor__FP4Moby(self);
        if (params->gasTrap != 0 && !GasTrapController_IsTripped__FP4Moby(params->gasTrap)) {
            self->phase = 0;
            Level10UberDoorLogic_Unlock__FP4Moby(self);
        }
        break;
    case 3:
        WaitForDoor(self);
        break;
    }
}
