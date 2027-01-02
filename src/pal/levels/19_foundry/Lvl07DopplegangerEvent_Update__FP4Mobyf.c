/* Lvl07DopplegangerEvent_Update__FP4Mobyf -- 864 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the doppleganger scene: when the player enters the first trigger the
 * camera and listener move to the doppleganger, which starts its patrol. Three
 * seconds after it reaches the second trigger the normal camera and controls
 * return.
 */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Moby Moby;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

/* One attack slot of an enemy controller. */
typedef struct AttackSlot {
    Moby *enemy;                            /* 0x00 */
    char pad_04[0x16];
    u16 flags;                              /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];                   /* 0x00 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;                   /* 0x58 */
} ControllerMoby;

typedef struct EventParams {
    void *startTrigger;                     /* 0x00 */
    void *watchTrigger;                     /* 0x04 */
    Moby *doppleganger;                     /* 0x08 */
    void *camera;                           /* 0x0C */
    ControllerMoby *controllers[4];         /* 0x10 */
} EventParams;

typedef struct EventState {
    u8 done;                                /* 0x00 */
} EventState;

struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    u8 mode;                                /* 0x45 */
    char pad_46[0xE];
    EventParams *params;                    /* 0x54 */
    EventState *state;                      /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} PLAYER;

typedef struct PlayerRef {
    PLAYER *player;
} PlayerRef;

extern PlayerRef g_pActivePlayer;
extern u8 g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern u8 g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern char D_L19_003BEFD8[];
extern const char D_L19_002B6AA8[];
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, u32 flags, int a3, int a4);
extern void CONTROLLER_SetActiveContext__FUi(u32 context);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int system, void (*update)(void), void *data, const MATRIX4 *from, float rate, void *context);
extern void Doppleganger_TurnOffImmunity__FP4Moby(Moby *moby);
extern void Doppleganger_StartPatrol__FP4Moby(Moby *moby);
extern void Doppleganger_SetSuspicionPoint__FP4MobyPC4VEC3(Moby *moby, const VEC3 *point);

/* Shows a help text until it is dismissed. */
#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

#define MOBY_POS(moby) ((VEC3 *)(moby)->matrix.m[3])

/* Makes the sound listener follow the given matrix instead of the camera. */
static __inline__ void OverrideListener(const MATRIX4 *matrix)
{
    g_update_listener_override = 1;
    g_update_listener_overrideMat = *matrix;
}

/* Marks the attack slots of all enemies but the doppleganger. */
static __inline__ void MarkOtherEnemies(EventParams *params)
{
    u32 i;
    u32 j;

    for (i = 0; i < 4; i++) {
        if (params->controllers[i] != 0) {
            for (j = 0; j < 12; j++) {
                AttackSlot *slot = &params->controllers[i]->data->slots[j];
                if (slot->enemy != 0 && slot->enemy != params->doppleganger) {
                    slot->flags |= 8;
                }
            }
        }
    }
}

void Lvl07DopplegangerEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    EventParams *params = self->params;
    EventState *state = self->state;
    u32 i;
    u32 j;

    switch (self->mode) {
    case 0:
        if (state->done) {
            Doppleganger_TurnOffImmunity__FP4Moby(params->doppleganger);
            Doppleganger_StartPatrol__FP4Moby(params->doppleganger);
            self->mode = 2;
        } else if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->startTrigger, &g_pActivePlayer.player->pos)) {
            const MATRIX4 *from;

            self->mode = 1;
            from = g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera,
                from, -1.0f / (0.5f * 25.0f), D_L19_003BEFD8);
            OverrideListener(&params->doppleganger->matrix);
            MarkOtherEnemies(params);
            SHOW_HELP(D_L19_002B6AA8, -0x3D);
            CONTROLLER_SetActiveContext__FUi(0x200);
            Doppleganger_StartPatrol__FP4Moby(params->doppleganger);
        }
        break;
    case 1:
        if (self->timer != 0.0f) {
            self->timer += dt;
            if (self->timer >= 3.0f) {
                CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                    0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, params->camera, -1.0f / (0.5f * 25.0f),
                    D_L19_003BEFD8);
                g_update_listener_override = 0;
                CONTROLLER_SetActiveContext__FUi(2);
                Doppleganger_TurnOffImmunity__FP4Moby(params->doppleganger);
                for (i = 0; i < 4; i++) {
                    ControllerMoby *controller = params->controllers[i];

                    if (controller != 0) {
                        AttackSlot *slots = controller->data->slots;

                        for (j = 0; j < 12; j++) {
                            if (slots[j].enemy != 0) {
                                controller->data->slots[j].flags &= ~8;
                            }
                        }
                    }
                }
                state->done = 1;
                self->mode = 2;
            }
        } else {
            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->watchTrigger, MOBY_POS(params->doppleganger))) {
                self->timer += dt;
                Doppleganger_SetSuspicionPoint__FP4MobyPC4VEC3(params->doppleganger, &g_pActivePlayer.player->pos);
            }
        }
        break;
    }
}
