/* SecurityConsoleController_Update__FP4Mobyf -- 784 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Waits until all three security consoles are sabotaged, shows the scene from its
 * own camera while the guards leave, then returns to the player with a hint.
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

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct ConsoleState {
    char pad_00[8];
    Moby *console;                  /* 0x08 */
} ConsoleState;

typedef struct DoorParams {
    char pad_00[0x25];
    unsigned char open;             /* 0x25 */
} DoorParams;

typedef struct ControllerParams {
    Moby *consoles[3];              /* 0x00 */
    Moby *guards;                   /* 0x0C: a group, its mode is the count */
    Moby *alertGuard;               /* 0x10 */
    MATRIX4 *camera;                /* 0x14 */
    Moby *door;                     /* 0x18 */
} ControllerParams;

extern char D_L13_003A1A70[];
extern const char D_L13_0029B1D8[];
extern const char D_L13_0029B1F0[];
extern void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(const VEC3 *direction, int a,
                                                                              float f, int blend);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void CasinoGuard_StartPath__FP4Moby(Moby *guard);
extern void CasinoGuard_StartAlertPath__FP4Moby(Moby *guard);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int duration, int a, int b);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int system,
                                                                          void *data);
extern MATRIX4 *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int system,
                                                                 void *data);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int system, MATRIX4 *(*update)(float *, float *, int, void *), void *data, const MATRIX4 *from,
    float rate, void *context);

/* The current camera matrix, or none before the first camera update. */
static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

#define SHOW_HELP(text, id, duration, a, b) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, duration, a, b); \
    } while (0)

/* A guard of the group, whose params are the list of its members. */
static __inline__ Moby **GetGuard(Moby *group, int index)
{
    return &((Moby **)group->params)[index];
}

void SecurityConsoleController_Update__FP4Mobyf(Moby *self, float dt)
{
    ControllerParams *params = self->params;

    switch (self->phase) {
    case 0: {
        Moby *first = ((ConsoleState *)params->consoles[0]->state)->console;
        Moby *second = ((ConsoleState *)params->consoles[1]->state)->console;
        Moby *third = ((ConsoleState *)params->consoles[2]->state)->console;

        if (first != 0 && first->mode == 1 && second != 0 && second->mode == 1 && third != 0
            && third->mode == 1) {
            const MATRIX4 *from = GetCameraMatrix();

            CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(
                (const VEC3 *)&params->camera->row[2], 0, 1.0f, 3);
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera, from,
                -1.0f / (0.5f * 25.0f), D_L13_003A1A70);
            CONTROLLER_SetActiveContext__FUi(0x1000);
            ((DoorParams *)params->door->params)->open = 1;
            self->timer = 1.0f;
            self->phase = 1;
        }
        break;
    }
    case 1:
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            int i;

            MOBY_DestroyMoby__FP4MobybN21(params->consoles[0], 1, 1, 1);
            MOBY_DestroyMoby__FP4MobybN21(params->consoles[1], 1, 1, 1);
            MOBY_DestroyMoby__FP4MobybN21(params->consoles[2], 1, 1, 1);
            for (i = params->guards->mode; i > 0;)
                CasinoGuard_StartPath__FP4Moby(*GetGuard(params->guards, --i));
            CasinoGuard_StartAlertPath__FP4Moby(params->alertGuard);
            self->mode = 0;
            self->timer = 2.5f;
            self->phase = 2;
            if (HUDHELP_WasShown__Fi(-0xE8))
                HUDHELP_ForgetHelpWasShown__Fi(-0xE8);
            SHOW_HELP(D_L13_0029B1D8, -0xE8, 0x89, 0, 0);
        }
        break;
    case 2:
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            self->timer = 0.5f;
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, params->camera, -1.0f / (0.5f * 25.0f),
                D_L13_003A1A70);
            CONTROLLER_SetActiveContext__FUi(2);
            self->phase = 3;
        }
        break;
    case 3:
        if (!HUDHELP_IsHelpShowing__Fv()) {
            if (HUDHELP_WasShown__Fi(-0xE9))
                HUDHELP_ForgetHelpWasShown__Fi(-0xE9);
            SHOW_HELP(D_L13_0029B1F0, -0xE9, 0x64, 1, 0);
            self->phase = 4;
        }
        break;
    }
}
