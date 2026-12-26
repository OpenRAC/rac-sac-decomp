/* GadgetBot_ActivatePlayer__FP6PLAYER -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands control to the player's gadget bot: resets its player data, aims the
 * camera and the game targeting at it, shows its health, and hides Clank.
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

typedef struct BotState {
    char pad_000[0x20C];
    unsigned int targetId;          /* 0x20C */
    float health;                   /* 0x210 */
} BotState;

typedef struct BotParams {
    char pad_00[0x38];
    struct Moby *dummy;             /* 0x38 */
} BotParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    BotParams *params;              /* 0x54 */
    BotState *state;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct ListNode {
    struct ListNode *next;          /* 0x00 */
    char pad_04[0x10];
    struct ListNode *prev;          /* 0x14 */
} ListNode;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[8];
    int vehicle;                    /* 0x26C */
    char pad_270[0x34];
    unsigned int targetId;          /* 0x2A4 */
    char pad_2A8[0x7EC];
    ListNode node;                  /* 0xA94 */
} PLAYER;

typedef struct GBP_PlayerData {
    char pad_00[0x68];
    float cameraOffset;             /* 0x68 */
} GBP_PlayerData;

struct ApeGeomInstance;
struct MobyType;

typedef struct ActiveBot {
    Moby *moby;                     /* 0x00 */
} ActiveBot;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

extern ActiveBot D_L04_00289A14;
extern GBP_PlayerData D_L04_003D2638;
extern ActivePlayer g_pActivePlayer;

extern void HUD_SetMainHudMode__F16eHUD_MAINHUDMODEUi(int mode, unsigned int flags);
extern void HUD_SetMaxHealth__Ff(float health);
extern void HUD_SetCurrentHealth__Ff(float health);
extern void GadgetBot_ResetPlayerData__FP14GBP_PlayerDataP4Moby(GBP_PlayerData *data, Moby *moby);
extern float GadgetBot_GetMaxHp__Fv(void);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *pos, int blend,
                                                                 float time,
                                                                 struct ApeGeomInstance *instance);
extern void CAMDRIVER_SetTargetFacing__FPC4VEC3(const VEC3 *facing);
extern void GAMETARGET_SetTargetMatrix__FPC7MATRIX4(const MATRIX4 *matrix);
extern void GAMETARGET_SetTargetMoby__FP4Moby(Moby *moby);
extern void GAMETARGET_SetTargetPos__FPC4VEC3(const VEC3 *pos);
extern PLAYER *DummyPlayer_GetPlayerFromMoby__FP4Moby(Moby *moby);
extern PLAYER *ClankPlr_GetClankPlayer__Fv(void);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern struct MobyType *MOBY_GetType__FUi(unsigned int id);

static __inline__ void Unlink(ListNode *node)
{
    if (node->prev != 0) {
        node->prev->next = node->next;
        if (node->next != 0)
            node->next->prev = node->prev;
        node->prev = 0;
    }
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *in, float scale)
{
    out->x += in->x * scale;
    out->y += in->y * scale;
    out->z += in->z * scale;
}

void GadgetBot_ActivatePlayer__FP6PLAYER(PLAYER *player)
{
    Moby *moby = player->moby;
    BotState *state;
    BotParams *params;
    VEC3 target;

    D_L04_00289A14.moby = moby;
    state = moby->state;
    params = moby->params;
    HUD_SetMainHudMode__F16eHUD_MAINHUDMODEUi(3, 3);
    Unlink(&player->node);
    player->vehicle = 1;
    GadgetBot_ResetPlayerData__FP14GBP_PlayerDataP4Moby(&D_L04_003D2638, moby);

    Copy(&target, (VEC3 *)&moby->matrix.row[3]);
    AddScaled(&target, (VEC3 *)&moby->matrix.row[1], D_L04_003D2638.cameraOffset);
    CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&target, 0, 0.0f, 0);
    CAMDRIVER_SetTargetFacing__FPC4VEC3((VEC3 *)&moby->matrix.row[2]);
    GAMETARGET_SetTargetMatrix__FPC7MATRIX4(&moby->matrix);
    GAMETARGET_SetTargetMoby__FP4Moby(moby);
    GAMETARGET_SetTargetPos__FPC4VEC3((VEC3 *)&moby->matrix.row[3]);

    HUD_SetMainHudMode__F16eHUD_MAINHUDMODEUi(3, 3);
    HUD_SetMaxHealth__Ff(GadgetBot_GetMaxHp__Fv());
    HUD_SetCurrentHealth__Ff(state->health);

    DummyPlayer_GetPlayerFromMoby__FP4Moby(params->dummy)->moby = moby;
    PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer.player, &moby->matrix);
    DummyPlayer_GetPlayerFromMoby__FP4Moby(params->dummy)->targetId = state->targetId;
    g_pActivePlayer.player->vehicle = 1;

    if (MOBY_GetType__FUi(0x9B5CFBD6) != 0 && ClankPlr_GetClankPlayer__Fv() != 0
        && ClankPlr_GetClankPlayer__Fv()->moby != 0)
        ClankPlr_GetClankPlayer__Fv()->moby->flags |= 0x20;
}
