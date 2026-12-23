/* HUD_UpdateHealthHudLifeBar__Fv -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the experience range of the held gadget and shows the HUD when the health changed.
 */

typedef struct GadgetState {
    char pad_00[0x44];
    int current;                /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x574];
    GadgetState *gadgets;       /* 0x574 */
    char pad_578[0x1FC];
    unsigned int powerLevel;    /* 0x774 */
} PLAYER;

typedef struct GadgetProgress {
    int exp;                    /* 0x00 */
    char pad_04[0x30];
} GadgetProgress;

typedef struct GlobalVars {
    char pad_00000[0x198FC];
    GadgetProgress gadget[1];   /* 0x198FC */
} GlobalVars;

typedef struct PowerLevelData {
    int unk_00;                 /* 0x0 */
    int exp;                    /* 0x4 */
} PowerLevelData;

/* One number shown by the HUD. */
typedef struct HudValue {
    int value;                  /* 0x0 */
} HudValue;

extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;
extern HudValue HUD_g_minExp;
extern HudValue HUD_g_maxExp;
extern HudValue HUD_g_currentExp;
extern float HUD_g_CurrentHealth;
extern float HUD_g_CurrentMaxHealth;
extern float D_L01_0025CE6C;
extern float D_L01_0025CE70;
extern PowerLevelData *GLOBALVARS_GetHeroPowerLevelDataByLevel__FP6PLAYERUi(PLAYER *player, unsigned int level);
extern void HUD_ShowAllMainGameHuds__Fv(void);

void HUD_UpdateHealthHudLifeBar__Fv(void)
{
    PLAYER *player = g_pActivePlayer;
    PowerLevelData *level = GLOBALVARS_GetHeroPowerLevelDataByLevel__FP6PLAYERUi(player, player->powerLevel);
    PowerLevelData *next = GLOBALVARS_GetHeroPowerLevelDataByLevel__FP6PLAYERUi(player, player->powerLevel + 1);

    if (level == 0 || next == 0 || level->exp >= next->exp) {
        HUD_g_minExp.value = 0;
        HUD_g_maxExp.value = 100;
        HUD_g_currentExp.value = 100;
    } else {
        HUD_g_currentExp.value = pGV->gadget[g_pActivePlayer->gadgets->current].exp;
        HUD_g_minExp.value = level->exp;
        HUD_g_maxExp.value = next->exp;
    }

    if (D_L01_0025CE6C != HUD_g_CurrentHealth || D_L01_0025CE70 != HUD_g_CurrentMaxHealth) {
        D_L01_0025CE6C = HUD_g_CurrentHealth;
        D_L01_0025CE70 = HUD_g_CurrentMaxHealth = HUD_g_CurrentMaxHealth == 0.0f ? 1.0f : HUD_g_CurrentMaxHealth;
        HUD_ShowAllMainGameHuds__Fv();
    }
}
