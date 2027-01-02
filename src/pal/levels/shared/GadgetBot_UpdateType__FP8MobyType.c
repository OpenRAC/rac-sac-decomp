/* GadgetBot_UpdateType__FP8MobyType -- 488 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame update shared by all gadget bots: player switching, commands from
 * the quick select ring, the command marker, and the restart once all are dead.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct BotTuning {
    char pad_00[0x10];
    float field_10;                 /* 0x10 */
} BotTuning;

typedef struct BotTuningHolder {
    char pad_00[0x54];
    BotTuning *tuning;              /* 0x54 */
} BotTuningHolder;

typedef struct GadgetBotParams {
    char pad_00[0x34];
    BotTuningHolder *holder;        /* 0x34 */
} GadgetBotParams;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    GadgetBotParams *params;        /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned char flags;            /* 0x64 */
    char pad_65[0x1B];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;             /* 0x3C */
} MobyType;

typedef struct PlayerMode {
    char pad_00[0x44];
    int kind;                       /* 0x44 */
} PlayerMode;

typedef struct PLAYER {
    char pad_00[0x574];
    PlayerMode *mode;               /* 0x574 */
} PLAYER;

typedef struct CircleConfig {
    char pad_00[0x34];
} CircleConfig;

typedef struct GBP_PlayerData {
    char pad_00[0x48];
    VEC3 markerPos;                 /* 0x48 */
    VEC3 markerNormal;              /* 0x54 */
    char pad_60[0xC];
    int command;                    /* 0x6C */
    int markerCount;                /* 0x70 */
} GBP_PlayerData;

extern PLAYER *g_pActivePlayer;
extern unsigned int g_frameCount;
extern Moby *D_L04_00289A14;            /* the bot under the player's control */
extern int D_L04_00289A24;              /* particle emitter of the marker */
extern CircleConfig D_L04_003CD938[];   /* one marker per command */
extern GBP_PlayerData D_L04_003D2638;

extern void SCRNQUICKSEL_RefreshMode__Fi(int mode);
extern int SCRNQUICKSEL_GetLastRingSelection__FUi(unsigned int mode);
extern void SCRNQUICKSEL_ResetLastRingSelection__FUi(unsigned int mode);
extern void GadgetBot_UpdatePlayerSwitching__FP8MobyType(MobyType *type);
extern void GadgetBot_UpdateStackFX__FP8MobyType(MobyType *type);
extern int GadgetBot_IsDead__FP4Moby(Moby *bot);
extern void GadgetBot_SetCurrentPlayerCommand__FUiUibT2(unsigned int command, unsigned int source,
    unsigned char force, unsigned char show);
extern void Circle_Emit__FPC4VEC3N20PC12CircleConfigi(const VEC3 *from, const VEC3 *pos, const VEC3 *normal,
    const CircleConfig *config, int emitter);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer,
    unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void LEVEL_RequestRestart__Fv(void);

static __inline__ int IsInMode(const PLAYER *player, int kind)
{
    return player->mode->kind == kind;
}

void GadgetBot_UpdateType__FP8MobyType(MobyType *type)
{
    int selection;
    unsigned int i;
    int alive;
    Moby *bot;

    if (IsInMode(g_pActivePlayer, 4)) {
        SCRNQUICKSEL_RefreshMode__Fi(4);
        GadgetBot_UpdatePlayerSwitching__FP8MobyType(type);
        GadgetBot_UpdateStackFX__FP8MobyType(type);

        selection = SCRNQUICKSEL_GetLastRingSelection__FUi(4);
        if (!GadgetBot_IsDead__FP4Moby(D_L04_00289A14) || selection == 2) {
            if (selection >= 0) {
                SCRNQUICKSEL_ResetLastRingSelection__FUi(4);
                GadgetBot_SetCurrentPlayerCommand__FUiUibT2(selection, 3, 0, 1);
            }
            if (D_L04_003D2638.markerCount != 0 && (g_frameCount & 7) == 0) {
                D_L04_003D2638.markerCount--;
                Circle_Emit__FPC4VEC3N20PC12CircleConfigi((VEC3 *)&D_L04_00289A14->pos, &D_L04_003D2638.markerPos,
                    &D_L04_003D2638.markerNormal, &D_L04_003CD938[D_L04_003D2638.command], D_L04_00289A24);
            }
        }

        alive = 0;
        for (i = 0; i < type->count; i++) {
            bot = &type->mobys[i];
            if ((bot->flags & 1)
                && (!GadgetBot_IsDead__FP4Moby(bot) || !MOBY_CheckMobyAnimDone__FPC4Mobyb(bot, 1)))
                alive++;
        }
        if (alive == 0) {
            FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
            if (FADEOVERLAY_IsAtFinalUpAlpha__Fv())
                LEVEL_RequestRestart__Fv();
        }

        bot = D_L04_00289A14;
        if (bot != 0)
            bot->params->holder->tuning->field_10 = 1.2f;
    }
}
