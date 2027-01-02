/* GadgetBot_Update__FP4Mobyf -- 1192 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates a gadget bot: registers it as an enemy and a target, runs its state
 * machine, and drives the camera and HUD when it is the controlled bot or its
 * floating health bar when it is not.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby {
    char pad_00[0x10];
    VEC4 forward;           /* 0x10 */
    VEC4 up;                /* 0x20 */
    VEC4 pos;               /* 0x30 */
    char pad_40[0x14];
    void *params;           /* 0x54 */
    void *state;            /* 0x58 */
    char pad_5C[0x10];
    unsigned int color;     /* 0x6C */
} Moby;

typedef struct PlayerMode {
    char pad_00[0x44];
    int mode;               /* 0x44 */
} PlayerMode;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *targetMoby;       /* 0x260 */
    char pad_264[8];
    int field_26C;          /* 0x26C */
    char pad_270[0x34];
    unsigned int targetId;  /* 0x2A4 */
    char pad_2A8[0x2CC];
    PlayerMode *mode;       /* 0x574 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;
} ActivePlayer;

typedef struct Navigate {
    char pad_00[0x34];
} Navigate;

typedef struct GadgetBotParams {
    Navigate navigate;      /* 0x00 */
    Moby *controller;       /* 0x34 */
    Moby *playerMoby;       /* 0x38 */
} GadgetBotParams;

typedef struct EnemySlot {
    char pad_00[0x1A];
    unsigned short flags;   /* 0x1A */
    char pad_1C[4];
} EnemySlot;

typedef struct ControllerState {
    EnemySlot enemies[12];  /* 0x000 */
    char pad_180[0xC];
    unsigned int targetId;  /* 0x18C */
} ControllerState;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct GadgetBotState {
    PLAYER *player;             /* 0x000 */
    char pad_004[0x20];
    StateMachine aiMachine;     /* 0x024 */
    StateMachine playerMachine; /* 0x038 */
    char pad_04C[0x1B8];
    int colorIndex;             /* 0x204 */
    int enemyIndex;             /* 0x208 */
    int targetId;               /* 0x20C */
    float health;               /* 0x210 */
    float shownHealth;          /* 0x214 */
    int healthBar;              /* 0x218 */
} GadgetBotState;

typedef struct GadgetBotCamera {
    char pad_00[0x68];
    float distance;         /* 0x68 */
    char pad_6C[8];
    unsigned char fading;   /* 0x74 */
} GadgetBotCamera;

typedef struct DRAW_RenderContext DRAW_RenderContext;

extern unsigned char D_L04_00289A10;
extern Moby *D_L04_00289A14;
extern const unsigned int D_L04_002CCC20[];
extern GadgetBotCamera D_L04_003D2638;
extern ActivePlayer g_pActivePlayer;
extern int G_levelId;

extern void GadgetBot_DrawHUD__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*callback)(const DRAW_RenderContext *, void *), void *data, unsigned int flags);
extern unsigned int GadgetBotGlobal_AreAllChallengesCompleted__FUi(unsigned int level);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius, float height);
extern void EnemyController_GetChasePos__FP4MobyUiP4VEC2(Moby *controller, unsigned int index, VEC2 *pos);
extern int ENEMYTARGET_AddTarget__FP4Moby(Moby *m);
extern void ENEMYTARGET_SetTargetAimOffsetY__FUif(unsigned int id, float offset);
extern void ENEMYTARGET_SetTargetMoby__FUiP4Moby(unsigned int id, Moby *m);
extern void ENEMYTARGET_SetTargetMatrix__FUiPC7MATRIX4(unsigned int id, Moby *m);
extern void ENEMYTARGET_SetTargetPos__FUiPC4VEC3(unsigned int id, const VEC4 *p);
extern PLAYER *DummyPlayer_GetPlayerFromMoby__FP4Moby(Moby *m);
extern void GadgetBot_ResetFlags__FP4Moby(Moby *m);
extern void Update__12StateMachinef(StateMachine *self, float dt);
extern void PLAYER_Enable__Fb(int enable);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void GadgetBotController_Reset__FbT0(int a, int b);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC4 *p, int flag, float f, void *inst);
extern void CAMDRIVER_SetTargetFacing__FPC4VEC3(const VEC4 *p);
extern void GAMETARGET_SetTargetMatrix__FPC7MATRIX4(Moby *m);
extern void GAMETARGET_SetTargetMoby__FP4Moby(Moby *m);
extern void GAMETARGET_SetTargetPos__FPC4VEC3(const VEC4 *p);
extern void HUD_SetMainHudMode__F16eHUD_MAINHUDMODEUi(int mode, unsigned int flags);
extern float GadgetBot_GetMaxHp__Fv(void);
extern void HUD_SetMaxHealth__Ff(float health);
extern void HUD_SetCurrentHealth__Ff(float health);
extern void GadgetBot_CamFlySetPos__FPC4VEC4(const VEC4 *pos);
extern void CAMDEBUG_SetHeroPosCallback__FPFPC4VEC4_v(void (*callback)(const VEC4 *));
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC4 *pos, int now);
extern void Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(Navigate *navigate, VEC4 *position);
extern int HUD3DHEALTHBAR_Add__FPC4VEC3fff(const VEC4 *pos, float health, float maxHealth, float scale);
extern void HUD3DHEALTHBAR_Refresh__FUiPC4VEC3fff(unsigned int id, const VEC4 *pos, float health, float maxHealth, float scale);
extern void HUD3DHEALTHBAR_FadeIn__FUif(unsigned int id, float time);

static __inline__ int IsMode(const PLAYER *player, int mode)
{
    return player->mode->mode == mode;
}

static __inline__ ControllerState *GetController(const GadgetBotParams *params)
{
    return (ControllerState *)params->controller->state;
}

static __inline__ void SetEnemyFlags(ControllerState *controller, int index, int flags)
{
    EnemySlot *enemy = &controller->enemies[index];

    enemy->flags |= flags;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *p, const VEC4 *dir, float scale)
{
    p->x += dir->x * scale;
    p->y += dir->y * scale;
    p->z += dir->z * scale;
}

static __inline__ void ScaleAdd(VEC4 *out, const VEC4 *p, const VEC4 *dir, float scale)
{
    out->x = p->x + dir->x * scale;
    out->y = p->y + dir->y * scale;
    out->z = p->z + dir->z * scale;
}

static __inline__ int NearlyEqual(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

void GadgetBot_Update__FP4Mobyf(Moby *moby, float dt)
{
    GadgetBotParams *params = (GadgetBotParams *)moby->params;
    GadgetBotState *state = (GadgetBotState *)moby->state;
    VEC4 pos;

    if (D_L04_00289A10 && !IsMode(g_pActivePlayer.player, 0) && !IsMode(g_pActivePlayer.player, 1)) {
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(GadgetBot_DrawHUD__FPC18DRAW_RenderContextPv, moby, 0);
    }

    GadgetBotGlobal_AreAllChallengesCompleted__FUi(G_levelId);

    if (state->enemyIndex == 0xFF) {
        state->enemyIndex = EnemyController_Add__FP4MobyT0P8Navigateff(params->controller, moby, &params->navigate, 0.1f, 0.1f);
        SetEnemyFlags(GetController(params), state->enemyIndex, 0x10);
        SetEnemyFlags(GetController(params), state->enemyIndex, 4);
    }
    if (state->targetId == -1) {
        state->targetId = ENEMYTARGET_AddTarget__FP4Moby(moby);
        ENEMYTARGET_SetTargetAimOffsetY__FUif(state->targetId, 0.275f);
        ENEMYTARGET_SetTargetMoby__FUiP4Moby(state->targetId, moby);
        GetController(params)->targetId = state->targetId;
    }
    if (state->player == 0) {
        state->player = DummyPlayer_GetPlayerFromMoby__FP4Moby(params->playerMoby);
    }

    if (!IsMode(g_pActivePlayer.player, 4)) {
        return;
    }

    GadgetBot_ResetFlags__FP4Moby(moby);
    if (moby == D_L04_00289A14) {
        Update__12StateMachinef(&state->playerMachine, dt);
        PLAYER_Enable__Fb(0);
        if (D_L04_003D2638.fading) {
            FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 2, 0);
            if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
                GadgetBotController_Reset__FbT0(0, 0);
                return;
            }
        }
        Copy(&pos, &moby->pos);
        AddScaled(&pos, &moby->forward, D_L04_003D2638.distance);
        CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&pos, 0, 0.0f, 0);
        CAMDRIVER_SetTargetFacing__FPC4VEC3(&moby->up);
        GAMETARGET_SetTargetMatrix__FPC7MATRIX4(moby);
        GAMETARGET_SetTargetMoby__FP4Moby(moby);
        GAMETARGET_SetTargetPos__FPC4VEC3(&moby->pos);
        moby->color = 0xFFFFFFFF;
        GetController(params)->targetId = state->targetId;
        HUD_SetMainHudMode__F16eHUD_MAINHUDMODEUi(3, 3);
        HUD_SetMaxHealth__Ff(GadgetBot_GetMaxHp__Fv());
        HUD_SetCurrentHealth__Ff(state->health);
        CAMDEBUG_SetHeroPosCallback__FPFPC4VEC4_v(GadgetBot_CamFlySetPos__FPC4VEC4);
        DummyPlayer_GetPlayerFromMoby__FP4Moby(params->playerMoby)->targetMoby = moby;
        PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer.player, moby);
        DummyPlayer_GetPlayerFromMoby__FP4Moby(params->playerMoby)->targetId = state->targetId;
        g_pActivePlayer.player->field_26C = 1;
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(&params->navigate, &moby->pos, 0);
        Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(&params->navigate, &moby->pos);
    } else {
        unsigned char same;

        Update__12StateMachinef(&state->aiMachine, dt);
        moby->color = D_L04_002CCC20[state->colorIndex];
        ScaleAdd(&pos, &moby->pos, &moby->forward, 0.7f);
        if (state->healthBar == -1) {
            state->healthBar = HUD3DHEALTHBAR_Add__FPC4VEC3fff(&pos, state->health, GadgetBot_GetMaxHp__Fv(), 3.0f);
        }
        HUD3DHEALTHBAR_Refresh__FUiPC4VEC3fff(state->healthBar, &pos, state->health, GadgetBot_GetMaxHp__Fv(), 3.0f);
        same = NearlyEqual(state->health, state->shownHealth);
        if (!same) {
            state->shownHealth = state->health;
            HUD3DHEALTHBAR_FadeIn__FUif(state->healthBar, 0.8f);
        }
    }

    if (GetController(params)->enemies[state->enemyIndex].flags & 1) {
        EnemyController_GetChasePos__FP4MobyUiP4VEC2(params->controller, state->enemyIndex, (VEC2 *)&pos);
    }
    ENEMYTARGET_SetTargetMatrix__FUiPC7MATRIX4(state->targetId, moby);
    ENEMYTARGET_SetTargetPos__FUiPC4VEC3(state->targetId, &moby->pos);
    ENEMYTARGET_SetTargetMoby__FUiP4Moby(state->targetId, moby);
}
