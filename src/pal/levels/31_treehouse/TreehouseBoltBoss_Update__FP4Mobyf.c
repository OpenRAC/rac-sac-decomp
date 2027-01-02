/* TreehouseBoltBoss_Update__FP4Mobyf -- 668 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the player look at the bolt boss: blends to its camera, steps through its
 * animations on request and returns to the player camera at the end.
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

typedef struct AnimNode {
    char pad_00[0x38];
    float time;                     /* 0x38 */
} AnimNode;

typedef struct MobyAnim {
    char pad_00[0xBC];
    AnimNode *node;                 /* 0xBC */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;             /* 0x45 */
    char pad_46[2];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct BoltBossParams {
    const void *trigger;            /* 0x00 */
    MATRIX4 *camera;                /* 0x04 */
} BoltBossParams;

typedef struct BoltBossState {
    char pad_00[0xC];
    int anim;                       /* 0x0C */
} BoltBossState;

extern PLAYER *g_pActivePlayer;
extern char D_L31_003889D0[];
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int slot, char *text, char *second, char *third, int flags);
extern int HUD_PromptGetLastInput__FPCc(const char *text);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b,
                                              float start);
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

/* Shows a prompt and returns the button that answered it. */
static __inline__ int AskPrompt(int id)
{
    char *text = GetStr__Fi(id);

    HUD_PromptShow__FiPcN21i(2, text, 0, 0, 0);
    return HUD_PromptGetLastInput__FPCc(text);
}

/* Holds the current animation at its first frame. */
static __inline__ void RewindAnim(Moby *moby)
{
    AnimNode *node = moby->anim->node;

    if (node != 0)
        node->time = 0.0f;
}

void TreehouseBoltBoss_Update__FP4Mobyf(Moby *self, float dt)
{
    BoltBossParams *params = self->params;
    BoltBossState *state = self->state;
    PLAYER *player = g_pActivePlayer;
    int anim;

    switch (self->mode) {
    case 0:
        RewindAnim(self);
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &player->pos)) {
            if (AskPrompt(0x775) == 1) {
                const MATRIX4 *from = GetCameraMatrix();

                CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                    0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera,
                    from, -1.0f / 25.0f, D_L31_003889D0);
                CONTROLLER_SetActiveContext__FUi(0x200);
                self->mode = 1;
            }
        }
        break;
    case 1:
        anim = MOBY_GetMobyAnim__FPC4Moby(self);
        if (anim == 7) {
            if (AskPrompt(0x777) == 1)
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, ++state->anim, 0.125f, 0, 1, 0.0f);
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            if (anim == 6) {
                if (AskPrompt(0x6B9) == 1) {
                    state->anim = 0;
                    MOBY_SnapMobyAnim__FP4MobyUif(self, 0, 0.0f);
                    self->mode = 2;
                    CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
                        0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, params->camera,
                        -1.0f / 25.0f, D_L31_003889D0);
                    CONTROLLER_SetActiveContext__FUi(2);
                }
            } else {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 7, 0.125f, 0, 1, 0.0f);
            }
        }
        break;
    case 2:
        RewindAnim(self);
        if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &player->pos))
            self->mode = 0;
        break;
    }
}
