/* SCRNSKINSCREEN_Update__Fv -- 1708 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the skin screen of the pause menu.
 *
 * In its normal state it turns the preview while a shoulder button is held and keeps the angle
 * between -pi and pi, puts on the selected skin when the player owns it, opens the purchase
 * question when he has enough titanium bolts, or moves through the forms of the preview. In its
 * second state it shows the purchase question and, on yes, takes the bolts and adds the skin
 * (with the giant form of Qwark's normal skins). It then rebuilds the preview when its form has
 * changed, and selects the menu line of the skin when the selected skin has changed.
 *
 * The number of bolts read before the payment and the item read before the purchase question are
 * not used. The retail code also clears the pointer to the shown object just before it stores the
 * new one. The helper WrapRange comes from OpenRAC/rac5-sm-decomp,
 * src/levels/01_pokitaru/LEVEL_01_0BD660.c; the angle it returns is not used here.
 */

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct MobyForm {
    char pad_00[0x34];
} MobyForm;

typedef struct DummySkinType {
    int field_00;
    MobyForm *forms;                /* 0x04 */
    int field_08;
    Moby *mobys;                    /* 0x0C */
} DummySkinType;

typedef struct PlayerSave {
    signed char skin;               /* 0x00 */
    char pad_01[3];
    int field_04[12];               /* 0x04 */
} PlayerSave;

typedef struct GlobalVars {
    char pad_00000[0x19900];
    PlayerSave players[4];          /* 0x19900 */
    char pad_199D0[4];
    unsigned int ownedSkins;        /* 0x199D4 */
} GlobalVars;

typedef struct SkinLine {
    int field_00;
    int field_04;
} SkinLine;

typedef struct tPAUSEMENU {
    int field_00;
    unsigned int count;             /* 0x04 */
} tPAUSEMENU;

typedef struct tPAUSEMENU_NODE {
    int text;                       /* 0x00 */
    char pad_04[0xCC];
    int skin;                       /* 0xD0 */
    unsigned int price;             /* 0xD4 */
} tPAUSEMENU_NODE;

/* The menu line found last. */
typedef struct SelNode {
    tPAUSEMENU_NODE *node;
} SelNode;

/* The object that shows the skin. */
typedef struct SelMoby {
    Moby *moby;
} SelMoby;

extern int G_levelId;
extern GlobalVars *pGV;
extern DummySkinType *G_pDummySkinType;
extern MobyForm *g_pMobyForm;
extern SkinLine D_L01_00264F28[];
extern SelNode D_L01_00264FB8;
extern int D_L01_00264FBC;
extern float D_L01_00264FC0;
extern unsigned char D_L01_00264FC4;
extern int D_L01_00264FC8;
extern int D_L01_00264FCC;
extern int D_L01_00264FD0;
extern int D_L01_00264FD4;
extern SkinLine *D_L01_00264FD8;
extern SelMoby D_L01_00264FDC;
extern const char D_L01_002A0678[];
extern tPAUSEMENU D_L01_003A95D8;
extern char D_L01_003A9680[];
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int context);
extern int CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(unsigned int context);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int PAUSEMODE_RequestPreviousPauseScreen__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, int argument);
extern tPAUSEMENU_NODE *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern tPAUSEMENU_NODE *PAUSEMENU_GetItemNode__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int item);
extern int PAUSEMENU_SetCurrentSelectedItem__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int item);
extern unsigned long long PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern unsigned int GLOBALVARS_GetPlayerTitaniumBoltCount__Fv(void);
extern int GLOBALVARS_SpendTitaniumBolts__FUi(unsigned int count);
extern int SCRNSKINSCREEN_CurrentPlayerDummySkinForm__Fv(void);
extern int SCRNSKINSCREEN_IsLevelAllowSkinChange__Fv(void);
extern int SCRNSKINSCREEN_CurrentPlayerType__Fv(void);
extern int QwarkNormal2Giant_SPHeroSkinID__FUi(unsigned int skin);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int duration, int a, int b);
extern char *GetStr__Fi(int id);
extern int sprintf(char *out, const char *format, ...);
extern int NextCharSkinIndex__Fv(void);
extern int PrevCharSkinIndex__Fv(void);
extern void HUDDIAG_Show__FUiPcN21(unsigned int type, char *title, char *yes, char *no);
extern int HUDDIAG_GetLastInput__Fv(void);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void func_L01_0A3BC8(void);
extern void func_L01_0A3D38(void);
extern void func_L01_0A52B0(void);

static __inline__ int HasFlag(unsigned int flag, unsigned int mask)
{
    return (mask & flag) != 0;
}

/* A truth value the size of a byte, returned by value. */
typedef struct {
    unsigned char value;
} Bool;

static __inline__ int IsAtLeast(int value, int low)
{
    return value >= low;
}

/* The normal skins of Qwark, each of which has a giant form. */
static __inline__ Bool IsNormalQwarkSkin(int skin)
{
    Bool result;

    result.value = 0;
    if (IsAtLeast(skin, 0x12)) {
        result.value = skin < 0x16;
    }
    return result;
}

/* 4 stands for a player without a skin of his own. */
static __inline__ int HasSkin(int player)
{
    return player != 4;
}

/* Brings an angle that has left the range back in at the other end. */
static __inline__ float WrapRange(float *p, float min, float max)
{
    float a = *p;

    if (a < min) {
        a = *p = max - (min - a);
    } else if (a > max) {
        a = *p = (a - max) + min;
    }
    return a;
}

void SCRNSKINSCREEN_Update__Fv(void)
{
#define SHOW_HELP_AGAIN_IF(condition, text, id) \
    do { \
        if (condition) { \
            HUDHELP_ForgetHelpWasShown__Fi(id); \
            HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
        } \
    } while (0)

    unsigned int buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    unsigned int held = CONTROLLER_GetButtonsPressedRightNowWithAnalog__FUi(0x16C4);
    int input;
    unsigned int i;

    switch (D_L01_00264FBC) {
    case 0:
        if (buttons & 0x400) {
            HUDSOUND_Play__F9eHUDSOUND(7);
            HUDSOUND_Play__F9eHUDSOUND(0);
            if (!PAUSEMODE_RequestPreviousPauseScreen__Fv()) {
                UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
            }
        }
        if (buttons & 0x10) {
            HUDSOUND_Play__F9eHUDSOUND(7);
            HUDSOUND_Play__F9eHUDSOUND(0);
            PAUSEMODE_RequestPreviousPauseScreen__Fv();
        } else if (held & 0x200) {
            D_L01_00264FC0 += 0.1f;
            WrapRange(&D_L01_00264FC0, -3.14159274f, 3.14159274f);
        } else if (held & 0x100) {
            D_L01_00264FC0 -= 0.1f;
            WrapRange(&D_L01_00264FC0, -3.14159274f, 3.14159274f);
        } else if (!(held & 1)) {
            if (!(held & 2)) {
                if (buttons & 0x80) {
                    tPAUSEMENU_NODE *item = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A95D8);
                    unsigned int bolts = GLOBALVARS_GetPlayerTitaniumBoltCount__Fv();
                    if (HasFlag(1 << item->skin, pGV->ownedSkins)) {
                        if (D_L01_00264FC8 == SCRNSKINSCREEN_CurrentPlayerDummySkinForm__Fv()
                            && SCRNSKINSCREEN_IsLevelAllowSkinChange__Fv()) {
                            int player = SCRNSKINSCREEN_CurrentPlayerType__Fv();
                            if (HasSkin(player)) {
                                if (player == 2) {
                                    pGV->players[2].skin = item->skin;
                                    pGV->players[3].skin = QwarkNormal2Giant_SPHeroSkinID__FUi(item->skin);
                                } else if (player == 3) {
                                    pGV->players[3].skin = QwarkNormal2Giant_SPHeroSkinID__FUi(item->skin);
                                    pGV->players[2].skin = item->skin;
                                } else if (player == 0 && G_levelId == 0x15) {
                                    pGV->players[0].skin = 2;
                                    HUDHELP_ForgetHelpWasShown__Fi(-0x2E);
                                    HUDHELP_showHelp__FPCciUibT3(0, -0x2E, 0xFFFFFFFF, 1, 0);
                                } else {
                                    pGV->players[player].skin = item->skin;
                                }
                                D_L01_00264FD0 = pGV->players[player].skin;
                                if (player == 1) {
                                    SHOW_HELP_AGAIN_IF(item->skin == 0xE, D_L01_002A0678, -0x176);
                                }
                                func_L01_0A3D38();
                                HUDSOUND_Play__F9eHUDSOUND(0xB);
                            }
                        }
                    } else if (bolts < item->price) {
                        HUDSOUND_Play__F9eHUDSOUND(0xC);
                    } else {
                        D_L01_00264FBC = 1;
                        PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A95D8);
                    }
                    sprintf(D_L01_003A9680, GetStr__Fi(0x704), GetStr__Fi(item->text));
                } else if (buttons & 0x40) {
                    HUDSOUND_Play__F9eHUDSOUND(0xB);
                    NextCharSkinIndex__Fv();
                    D_L01_00264FC4 = 1;
                    D_L01_00264FC8 = D_L01_00264FD4;
                } else if (buttons & 0x20) {
                    HUDSOUND_Play__F9eHUDSOUND(0xB);
                    PrevCharSkinIndex__Fv();
                    D_L01_00264FC4 = 1;
                    D_L01_00264FC8 = D_L01_00264FD4;
                } else {
                    PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_003A95D8, buttons);
                }
            }
        }
        break;
    case 1:
        HUDDIAG_Show__FUiPcN21(3, D_L01_003A9680, GetStr__Fi(0x71C), GetStr__Fi(0x71E));
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1) {
            tPAUSEMENU_NODE *item = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A95D8);
            unsigned int price = item->price;

            GLOBALVARS_GetPlayerTitaniumBoltCount__Fv();
            GLOBALVARS_SpendTitaniumBolts__FUi(price);
            pGV->ownedSkins |= 1 << item->skin;
            if (IsNormalQwarkSkin(item->skin).value) {
                pGV->ownedSkins |= 1 << QwarkNormal2Giant_SPHeroSkinID__FUi(item->skin);
            }
            func_L01_0A3D38();
            HUDSOUND_Play__F9eHUDSOUND(1);
            D_L01_00264FBC = 0;
        } else if (input == 2) {
            HUDSOUND_Play__F9eHUDSOUND(7);
            D_L01_00264FBC = 0;
        }
        break;
    }

    if (D_L01_00264FC4) {
        D_L01_00264FC4 = 0;
        D_L01_00264FD8 = &D_L01_00264F28[D_L01_00264FC8];
        MOBY_DestroyMoby__FP4MobybN21(D_L01_00264FDC.moby, 0, 0, 1);
        D_L01_00264FDC.moby = 0;
        D_L01_00264FDC.moby = &G_pDummySkinType->mobys[D_L01_00264FC8];
        g_pMobyForm = &G_pDummySkinType->forms[D_L01_00264FC8];
        func_L01_0A3BC8();
        func_L01_0A3D38();
    }

    D_L01_00264FB8.node = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A95D8);
    if (D_L01_00264FB8.node->skin != D_L01_00264FCC) {
        D_L01_00264FCC = D_L01_00264FB8.node->skin;
        for (i = 0; i < D_L01_003A95D8.count; i++) {
            tPAUSEMENU_NODE *node = PAUSEMENU_GetItemNode__FP10tPAUSEMENUUi(&D_L01_003A95D8, i);

            if (node->skin == D_L01_00264FCC) {
                PAUSEMENU_SetCurrentSelectedItem__FP10tPAUSEMENUUi(&D_L01_003A95D8, i);
                D_L01_00264FB8.node = node;
                func_L01_0A52B0();
                break;
            }
        }
    }
    func_L01_0A3D38();
    func_L01_0A52B0();
}
