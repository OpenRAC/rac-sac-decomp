/* Update__11MissionFailf -- 460 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the failed mission: turns the camera to the cause, shows the text and the
 * screen tint, then fades out and asks for the level to restart.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

/* What the failed mission shows, filled in by whoever makes it fail. */
typedef struct FailData {
    Moby *moby;                     /* 0x00 */
    float time;                     /* 0x04 */
    int text;                       /* 0x08 */
    float fade;                     /* 0x0C */
    unsigned char fullFade;         /* 0x10 */
} FailData;

typedef struct StateMachine {
    char pad_00[0xC];
    FailData *data;                 /* 0x0C */
    struct PLAYER *player;          /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    int abilities;                  /* 0x264 */
    char pad_268[0x10B];
    unsigned char unk_373;          /* 0x373 */
    char pad_374[0x48];
    int anim;                       /* 0x3BC */
    char pad_3C0[0xE30];
    int unk_11F0;                   /* 0x11F0 */
} PLAYER;

typedef struct tCALLBACKQUEUE_DATA tCALLBACKQUEUE_DATA;

extern tCALLBACKQUEUE_DATA HUD_CallbackQuePreRender;
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time,
                                                          int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time,
                                                        int blend);
extern float CAMERA_GetFov__Fv(void);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC3 *target, float weight, float fov,
                                                      int snap);
extern void CLANK_MissionFailedText__FPv(void *data);
extern int CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(tCALLBACKQUEUE_DATA *queue,
    void (*callback)(void *), void *data);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int slot, char *text, char *b, char *c, int d);
extern void CLANK_MissionFailedScreenColor__Ff(float amount);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha,
    unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void GLOBALVARS_CountPlayerDeath__Fv(void);
extern void PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(PLAYER *player);

static __inline__ void SnapAnim(PLAYER *player, int anim)
{
    player->anim = anim;
    MOBY_SnapMobyAnim__FP4MobyUif(player->moby, anim, 0.0f);
}

void Update__11MissionFailf(State *self, float dt)
{
    PLAYER *player = self->machine->player;
    FailData *data = self->machine->data;
    float limit;

    player->unk_373 = 1;
    player->abilities &= ~0x20;
    player->abilities |= 2;
    player->unk_11F0 &= ~2;

    if (data->moby != 0) {
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(5.0f, 100, 1.0f, 2);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(2.0f, 100, 1.0f, 2);
        CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(&data->moby->pos, 1.0f, -CAMERA_GetFov__Fv(), 0);
    }

    CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(&HUD_CallbackQuePreRender,
        CLANK_MissionFailedText__FPv, 0);
    if (data->text != -1)
        HUD_PromptShow__FiPcN21i(0, GetStr__Fi(data->text), 0, 0, 0);

    data->fade += 0.04f;
    limit = data->fullFade ? 1.0f : 0.2f;
    if (data->fade > limit)
        data->fade = limit;
    CLANK_MissionFailedScreenColor__Ff(data->fade);

    data->time += 1.0f / 25.0f;
    if (data->time >= 4.0f) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            SnapAnim(player, 0);
            GLOBALVARS_CountPlayerDeath__Fv();
            PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(player);
        }
    }
}
