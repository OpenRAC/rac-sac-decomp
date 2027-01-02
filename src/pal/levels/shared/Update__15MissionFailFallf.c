/* Update__15MissionFailFallf -- 436 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a fall that fails the mission: shows the message, darkens
 * the screen, then either switches to the mission-failed state or fades out,
 * counts the death and restarts the level. The result of the
 * callback registration is dropped.
 */

struct Moby;

typedef struct FailData {
    struct Moby *moby;              /* 0x00 */
    float time;                     /* 0x04 */
    int textId;                     /* 0x08 */
    float alpha;                    /* 0x0C */
    unsigned char unk_10;           /* 0x10 */
} FailData;

typedef struct State {
    char pad_00[0x4];
} State;

typedef struct StateMachine {
    char pad_00[0x194];
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x260];
    struct Moby *moby;              /* 0x260 */
    char pad_264[0x158];
    int unk_3BC;                    /* 0x3BC */
    char pad_3C0[0x6F4];
    StateMachine states;            /* 0xAB4 */
    State stateMissionFail;         /* 0xC48 */
    char pad_C4C[0x5A5];
    unsigned char unk_11F1;         /* 0x11F1 */
} PLAYER;

typedef struct StateContext {
    char pad_00[0xC];
    FailData *data;                 /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} StateContext;

typedef struct MissionFailFall {
    char pad_00[0x4];
    StateContext *context;          /* 0x04 */
} MissionFailFall;

struct tCALLBACKQUEUE_DATA;

extern struct tCALLBACKQUEUE_DATA HUD_CallbackQuePreRender;

extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void Update__4Fallf(MissionFailFall *self, float dt);
extern void CLANK_MissionFailedText__FPv(void *arg);
extern int CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(struct tCALLBACKQUEUE_DATA *queue,
    void (*callback)(void *), void *arg);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int slot, char *text, char *text2, char *text3, int flags);
extern void CLANK_MissionFailedScreenColor__Ff(float alpha);
extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);
extern void SetFailData__11MissionFailP4Mobyifb(struct State *self, struct Moby *moby, int textId,
    float alpha, int flag);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha,
    unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void MOBY_SnapMobyAnim__FP4MobyUif(struct Moby *moby, unsigned int anim, float t);
extern void GLOBALVARS_CountPlayerDeath__Fv(void);
extern void PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(PLAYER *player);

static __inline__ void StartMissionFail(PLAYER *player, struct Moby *moby, int textId, float alpha)
{
    State *state = &player->stateMissionFail;

    SetActiveState__12StateMachineP5State(&player->states, state);
    SetFailData__11MissionFailP4Mobyifb(state, moby, textId, alpha, 1);
}

void Update__15MissionFailFallf(MissionFailFall *self, float dt)
{
    FailData *data = self->context->data;
    PLAYER *player = self->context->player;
    unsigned char mode;

    CONTROLLER_SetActiveContext__FUi(0x200);
    Update__4Fallf(self, dt);
    data->time += 1.0f / 25.0f;
    CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(&HUD_CallbackQuePreRender,
        CLANK_MissionFailedText__FPv, 0);
    if (data->textId != -1)
        HUD_PromptShow__FiPcN21i(0, GetStr__Fi(data->textId), 0, 0, 0);
    data->alpha += 0.04f;
    if (data->alpha > 1.0f)
        data->alpha = 1.0f;
    CLANK_MissionFailedScreenColor__Ff(data->alpha);
    mode = player->unk_11F1;
    if (data->alpha < 1.0f && mode == 1) {
        StartMissionFail(player, data->moby, data->textId, data->alpha);
    } else if (data->time >= 4.0f) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            player->unk_3BC = 0;
            MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 0, 0.0f);
            GLOBALVARS_CountPlayerDeath__Fv();
            PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(player);
        }
    }
}
