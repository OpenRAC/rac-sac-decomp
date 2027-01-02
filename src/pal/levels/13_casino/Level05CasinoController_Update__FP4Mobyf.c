/* Level05CasinoController_Update__FP4Mobyf -- 3300 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the casino mission: plays the end movie at the exit, steps the camera
 * scenes with the guards, shows the help texts in their order, and advances
 * the patrol as the player reaches each part of the casino. As in the retail, two
 * help steps are decremented and then incremented again, so that they repeat, and the
 * listener matrix is copied without a test even when there is no camera matrix.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];                  /* 0x00 */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00, position in the last row */
    MobyType *type;                 /* 0x40 */
    char pad_44[2];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x0D];
    void *params;                   /* 0x54 */
    void *vars;                     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x344 - 0x3C];
    int state;                      /* 0x344 */
    char pad_348[0x3B4 - 0x348];
    Moby *gadget;                   /* 0x3B4 */
} PLAYER;

typedef struct State {
    char pad_00[0x68];
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    char pad_08[0x20];
} StateMachine;

typedef struct FocusParams {
    char pad_00[0x25];
    unsigned char reached;          /* 0x25 */
} FocusParams;

typedef struct CasinoParams {
    char pad_00[0x40];
    struct Curve *lastPath;         /* 0x40 */
    char pad_44[8];
    struct Trigger *trigger_4C;     /* 0x4C */
    struct Trigger *trigger_50;     /* 0x50 */
    struct Trigger *trigger_54;     /* 0x54 */
    char pad_58[8];
    struct Trigger *exitTrigger;    /* 0x60 */
    Moby *talkingGuard;             /* 0x64 */
    char pad_68[8];
    Moby *walkingGuard;             /* 0x70 */
    struct Trigger *guardTrigger;   /* 0x74 */
    char pad_78[4];
    Moby *weaponPickup;             /* 0x7C */
    Moby *camera_80;                /* 0x80 */
    Moby *camera_84;                /* 0x84 */
    Moby *camera_88;                /* 0x88 */
    Moby *camera_8C;                /* 0x8C */
    Moby *camera_90;                /* 0x90 */
    Moby *camera_94;                /* 0x94 */
    Moby *camera_98;                /* 0x98 */
    struct Trigger *focusTrigger;   /* 0x9C */
    Moby *focusMoby;                /* 0xA0 */
} CasinoParams;

typedef struct CasinoVars {
    unsigned char area;             /* 0x00 */
    unsigned char unk_01;           /* 0x01 */
    unsigned char helpStep;         /* 0x02 */
    unsigned char scene;            /* 0x03 */
    unsigned char sceneStep;        /* 0x04 */
    float sceneTimer;               /* 0x08 */
    float talkTimer;                /* 0x0C */
    unsigned char explainTarget;    /* 0x10 */
    unsigned char guardWaits;       /* 0x11 */
    Moby *camFocus;                 /* 0x14 */
    char pad_18[0x58];
    StateMachine machine;           /* 0x70 */
    State patrol;                   /* 0x98 */
    State pointGun;                 /* 0x100 */
} CasinoVars;

struct Alert_Config;
struct BlendToCameraContext;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern struct BlendToCameraContext D_L13_003A0FD8;
extern const struct Alert_Config D_L13_0029E1B0;
extern char D_L13_0029A370[];
extern char D_L13_0029A388[];
extern char D_L13_0029A3A0[];
extern char D_L13_0029A3B8[];
extern char D_L13_0029A3D0[];
extern char D_L13_0029A3E8[];
extern char D_L13_0029A408[];
extern char D_L13_0029A420[];
extern char D_L13_0029A438[];
extern char D_L13_0029A458[];
extern char D_L13_0029A470[];
extern char D_L13_0029A488[];
extern char D_L13_0029A4A0[];

extern void CasinoController_FirstUpdate__FP4Moby(Moby *moby);
extern void CasinoController_MovieFinishedCB__FPv(void *data);
extern void Update__12StateMachinef(StateMachine *machine, float dt);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const VEC3 *point);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
struct AglMovie;
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, int a1, void (*finished)(void *), void *data, int a4, int a5);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern float *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int id, void *update, void *data, const MATRIX4 *from, float speed, struct BlendToCameraContext *context);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC3 *target, float weight, float fov, int snap);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern void CasinoGuard_StartTalk__FP4MobyT0(Moby *guard, Moby *partner);
extern void CasinoGuard_EndTalk__FP4Moby(Moby *guard);
extern void CasinoGuard_StartPath__FP4Moby(Moby *guard);
extern void GemGuard_EndTalk__FP4Moby(Moby *moby);
extern void HitPoint__15GemGuard_Patrol(State *patrol);
extern void SetPath__15GemGuard_PatrolP5Curve(State *patrol, struct Curve *path);
extern void WeaponPickup_ForceDelivery__FP4Moby(Moby *pickup);
extern int WeaponPickup_HasBeenDelivered__FP4Moby(Moby *pickup);
extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern int HoloMonocle_GetLastCheckInfo__FP4Moby(Moby *monocle);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int frames, int a3, int a4);
extern int rand(void);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int Alert_CanEnemySeeHeroNoAlertMoby__FP4MobyPC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
    Moby *moby, const MATRIX4 *matrix, const VEC3 *target, const struct Alert_Config *config, int a4, unsigned int a5);

#define POSITION(moby) ((const VEC3 *)(moby)->matrix.m[3])

#define BLEND_SPEED (-1.0f / (0.5f * 25.0f))

/* Blends to the fixed camera of a moby. */
#define BLEND_TO_MOBY(camera)                                                   \
    {                                                                           \
        const MATRIX4 *from = GetCameraMatrix();                                \
        CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext( \
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, camera, from, BLEND_SPEED, &D_L13_003A0FD8); \
    }

/* Blends from the fixed camera of a moby back to the player's camera. */
#define BLEND_TO_PLAYER(camera)                                                 \
    CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext( \
        0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, &(camera)->matrix, BLEND_SPEED, &D_L13_003A0FD8)

/* Shows a help text of the mission. */
#define SHOW_HELP(text, id, frames, a3)                                         \
    do {                                                                        \
        HUDHELP_showHelp__FPCciUibT3(text, id, frames, a3, 0);                  \
    } while (0)

/* Shows a help text even if it has been shown before. */
#define SHOW_HELP_AGAIN(text, id, frames, a3)                                   \
    do {                                                                        \
        if (HUDHELP_WasShown__Fi(id))                                           \
            HUDHELP_ForgetHelpWasShown__Fi(id);                                 \
        HUDHELP_showHelp__FPCciUibT3(text, id, frames, a3, 0);                  \
    } while (0)

/* Lets the four hints about the monocle be shown again. */
#define FORGET_MONOCLE_HELP()                                                   \
    {                                                                           \
        HUDHELP_ForgetHelpWasShown__Fi(-0x26);                                  \
        HUDHELP_ForgetHelpWasShown__Fi(-0x27);                                  \
        HUDHELP_ForgetHelpWasShown__Fi(-0x28);                                  \
        HUDHELP_ForgetHelpWasShown__Fi(-0x29);                                  \
    }

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void OverrideListener(const MATRIX4 *mat)
{
    g_update_listener_override = 1;
    g_update_listener_overrideMat = *mat;
}

static __inline__ int IsInState(const StateMachine *machine, const State *state)
{
    return machine->current == state;
}

/* The world a level belongs to, three levels to a world; 0 for the front end. */
static __inline__ int GetWorld(void)
{
    return G_levelId ? (G_levelId - 1) / 3 + 1 : 0;
}

void Level05CasinoController_Update__FP4Mobyf(Moby *self, float dt)
{
    PLAYER *player = g_pActivePlayer;
    CasinoParams *params = self->params;
    CasinoVars *vars = self->vars;
    Moby *monocle;
    const VEC3 *pos;

    if (self->phase == 0) {
        CasinoController_FirstUpdate__FP4Moby(self);
        return;
    }
    Update__12StateMachinef(&vars->machine, dt);
    if (self->phase != 6 && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->exitTrigger, &g_pActivePlayer->pos)) {
        if (!GLOBAL_GetFlagBitU16__FUiUc((GetWorld() - 1) * 2, 1)) {
            VID_MovieRequest__FUibPFPv_vPviT1(1, 1, CasinoController_MovieFinishedCB__FPv, 0, 0, 1);
        } else {
            CasinoController_MovieFinishedCB__FPv(0);
        }
        self->phase = 6;
        return;
    }

    switch (vars->scene) {
    case 1:
        OverrideListener(GetCameraMatrix());
        switch (vars->sceneStep) {
        case 0:
            vars->sceneTimer -= dt;
            if (vars->sceneTimer <= 0.0f) {
                BLEND_TO_MOBY(params->camera_84);
                vars->sceneStep = 1;
                vars->sceneTimer = 13.0f;
                CasinoGuard_StartTalk__FP4MobyT0(params->talkingGuard, 0);
            }
            break;
        case 1:
            vars->sceneTimer -= dt;
            if (vars->sceneTimer <= 0.0f) {
                BLEND_TO_MOBY(params->camera_88);
                vars->sceneStep = 2;
                vars->sceneTimer = 2.5f;
                HitPoint__15GemGuard_Patrol(&vars->patrol);
                CasinoGuard_EndTalk__FP4Moby(params->talkingGuard);
            }
            break;
        case 2:
            vars->sceneTimer -= dt;
            if (vars->sceneTimer <= 0.0f) {
                BLEND_TO_MOBY(params->camera_8C);
                vars->sceneStep = 3;
                vars->sceneTimer = 2.75f;
                self->phase = 4;
            }
            break;
        case 3:
            vars->sceneTimer -= dt;
            if (vars->sceneTimer <= 0.0f) {
                BLEND_TO_MOBY(params->camera_90);
                WeaponPickup_ForceDelivery__FP4Moby(params->weaponPickup);
                vars->sceneStep = 4;
            }
            break;
        case 4:
            if (WeaponPickup_HasBeenDelivered__FP4Moby(params->weaponPickup)) {
                BLEND_TO_MOBY(params->camera_80);
                CONTROLLER_SetActiveContext__FUi(2);
                vars->scene = 3;
                g_update_listener_override = 0;
            }
            break;
        }
        break;
    case 2:
        vars->talkTimer -= dt;
        if (vars->talkTimer <= 0.0f) {
            GemGuard_EndTalk__FP4Moby(self);
            HitPoint__15GemGuard_Patrol(&vars->patrol);
        }
        switch (vars->sceneStep) {
        case 5:
            vars->sceneTimer -= dt;
            if (vars->sceneTimer <= 0.0f) {
                BLEND_TO_MOBY(params->camera_98);
                vars->sceneStep = 6;
                vars->sceneTimer = 7.0f;
            }
            break;
        case 6:
            vars->sceneTimer -= dt;
            if (vars->sceneTimer <= 0.0f) {
                BLEND_TO_PLAYER(params->camera_98);
                CONTROLLER_SetActiveContext__FUi(2);
                vars->scene = 0;
            }
            break;
        }
        break;
    case 3:
        if (CONTROLLER_GetButtonsPressedWithAnalog__FUi(2)) {
            BLEND_TO_PLAYER(params->camera_80);
            vars->scene = 0;
        }
        break;
    }

    if (vars->camFocus != 0) {
        if (!(vars->camFocus->flags & 1)) {
            vars->camFocus = 0;
        } else {
            if (!((FocusParams *)params->focusMoby->params)->reached
                && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->focusTrigger, POSITION(vars->camFocus))) {
                ((FocusParams *)params->focusMoby->params)->reached = 1;
            }
            CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(POSITION(vars->camFocus), 1.0f, 0.0f, 0);
        }
    }

    if (vars->explainTarget && CLANK_IsDisguised__FP6PLAYER(player)) {
        SHOW_HELP_AGAIN(D_L13_0029A370, -0x2A, 0xFFFFFFFF, 1);
        vars->explainTarget = 0;
    }

    monocle = player->gadget;
    if (vars->explainTarget && monocle != 0 && monocle->type->id == 0x7766B1F5
        && FIRSTPERSON_IsActive__FP6PLAYER(player)) {
        switch (HoloMonocle_GetLastCheckInfo__FP4Moby(monocle)) {
        case 2: {
            const char *text;
            int id;

            if (rand() * (1.0f / 2147483648.0f) <= 0.5f) {
                text = D_L13_0029A388;
                id = -0x27;
            } else {
                text = D_L13_0029A3A0;
                id = -0x28;
            }
            HUDHELP_showHelp__FPCciUibT3(text, id, 50, 1, 0);
            break;
        }
        case 4:
            HUDHELP_showHelp__FPCciUibT3(D_L13_0029A3B8, -0x29, 50, 1, 0);
            break;
        case 5:
            HUDHELP_showHelp__FPCciUibT3(D_L13_0029A3D0, -0x26, 75, 1, 0);
            break;
        case 6:
            FORGET_MONOCLE_HELP();
            break;
        }
    } else {
        FORGET_MONOCLE_HELP();
    }

    switch (self->phase) {
    case 2:
    case 6:
        return;
    case 3:
        break;
    case 4:
        switch (vars->helpStep) {
        case 0:
            SHOW_HELP(D_L13_0029A3E8, -0xE6, 150, 0);
            self->timer = 6.5f;
            self->phase = 5;
            break;
        case 1:
            SHOW_HELP(D_L13_0029A408, -0xE7, 300, 0);
            self->phase = 3;
            break;
        case 2:
            SHOW_HELP(D_L13_0029A420, -0x24, 125, 1);
            vars->helpStep--;
            self->timer = 30.0f;
            self->phase = 5;
            break;
        case 3:
            if (!FIRSTPERSON_IsActive__FP6PLAYER(player) || player->state != 0x18) {
                SHOW_HELP_AGAIN(D_L13_0029A438, -0x25, 200, 1);
            }
            vars->helpStep--;
            self->timer = 30.0f;
            self->phase = 5;
            break;
        case 4:
            SHOW_HELP_AGAIN(D_L13_0029A458, -0x22, 125, 1);
            self->phase = 3;
            break;
        case 5:
            SHOW_HELP_AGAIN(D_L13_0029A470, -0xEC, 175, 0);
            self->timer = 7.0f;
            self->phase = 5;
            vars->scene = 2;
            vars->sceneTimer = 8.5f;
            vars->talkTimer = 10.0f;
            BLEND_TO_MOBY(params->camera_94);
            vars->sceneStep = 5;
            CONTROLLER_SetActiveContext__FUi(0x1000);
            break;
        case 6:
            SHOW_HELP_AGAIN(D_L13_0029A488, -0xF2, 25, 0);
            self->timer = 1.5f;
            self->phase = 5;
            break;
        case 7:
            SHOW_HELP_AGAIN(D_L13_0029A4A0, -0x23, 175, 1);
            self->phase = 3;
            break;
        }
        vars->helpStep++;
        break;
    case 5:
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            self->phase = 4;
        }
        break;
    }

    if (vars->helpStep == 2 && !(params->weaponPickup->flags & 1)) {
        vars->helpStep++;
        self->phase = 4;
    } else if (vars->helpStep == 3 && CLANK_IsDisguised__FP6PLAYER(player)) {
        vars->helpStep++;
        self->phase = 3;
    }

    pos = POSITION(self);
    if (vars->guardWaits && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->guardTrigger, pos)) {
        CasinoGuard_StartPath__FP4Moby(params->walkingGuard);
        vars->guardWaits = 0;
    } else if (vars->area == 3
        && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger_4C, &g_pActivePlayer->pos)) {
        HitPoint__15GemGuard_Patrol(&vars->patrol);
        vars->helpStep = 4;
        self->phase = 4;
    } else if (vars->area < 6
        && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger_50, &g_pActivePlayer->pos)) {
        vars->unk_01 = 2;
        vars->helpStep = 5;
        vars->area = 5;
        SetPath__15GemGuard_PatrolP5Curve(&vars->patrol, params->lastPath);
        HitPoint__15GemGuard_Patrol(&vars->patrol);
    } else if (vars->area == 7
        && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger_54, &g_pActivePlayer->pos)) {
        vars->helpStep = 5;
        self->phase = 4;
        HitPoint__15GemGuard_Patrol(&vars->patrol);
    }

    if (IsInState(&vars->machine, &vars->patrol)
        && Alert_CanEnemySeeHeroNoAlertMoby__FP4MobyPC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
            self, &self->matrix, ENEMYTARGET_GetTargetPos__FUi(0), &D_L13_0029E1B0, 0, 1)) {
        SetActiveState__12StateMachineP5State(&vars->machine, &vars->pointGun);
    }
}
