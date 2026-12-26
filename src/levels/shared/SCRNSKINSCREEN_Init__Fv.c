/* SCRNSKINSCREEN_Init__Fv -- 592 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the skin screen: finds the form of the player, fills and colours the menu of skins, takes
 * the display model of that form, finds the current skin and selects its menu line. As in the retail
 * code, a current skin of 0 would take the default skin of the form and, for player types 2 and 3, set
 * the saved skin of the other of the two to its default. SelectedSPHeroSkinID__F8PLR_TYPE never returns
 * 0, so this branch does not run.
 */

typedef struct GadgetState {
    char pad_00[0x44];
    int set;                        /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x574];
    GadgetState *gadgets;           /* 0x574 */
} PLAYER;

typedef struct PlayerSave {
    signed char skin;               /* 0x00 */
    char pad_01[3];
    int field_04[12];               /* 0x04 */
} PlayerSave;

typedef struct GlobalVars {
    char pad_00000[0x19900];
    PlayerSave players[4];          /* 0x19900 */
} GlobalVars;

typedef struct McpGlobals {
    char pad_000[0x2F8];
    signed char skin;               /* 0x2F8 */
} McpGlobals;

typedef struct MobyForm {
    char pad_00[0x34];
} MobyForm;

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct DummySkinType {
    int field_00;
    MobyForm *forms;                /* 0x04 */
    int field_08;
    Moby *mobys;                    /* 0x0C */
} DummySkinType;

typedef struct SkinLine {
    int field_00;
    int field_04;
} SkinLine;

typedef struct tPAUSEMENU {
    int field_00;
    unsigned int count;             /* 0x04 */
} tPAUSEMENU;

typedef struct tPAUSEMENU_NODE {
    char pad_00[0xD0];
    int value;                      /* 0xD0 */
} tPAUSEMENU_NODE;

/* The selected menu line and the display model are taken as structures of one pointer: with plain
   pointers the compiler schedules the code around the stores to them in another way than the retail
   code. The real types are not known. */
typedef struct SelNode { tPAUSEMENU_NODE *node; } SelNode;
typedef struct SelMoby { Moby *moby; } SelMoby;

extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;
extern McpGlobals *g_pMcpGlobals;
extern DummySkinType *G_pDummySkinType;
extern MobyForm *g_pMobyForm;
extern SkinLine D_L01_00264F28[];
extern int D_L01_00264FA0[];
extern int hideSkinMoby_L01_264FB0;
extern float D_L01_00264FB4;
extern SelNode D_L01_00264FB8;
extern int D_L01_00264FBC;
extern int D_L01_00264FC8;
extern int D_L01_00264FCC;
extern int D_L01_00264FD0;
extern int D_L01_00264FD4;
extern SkinLine *D_L01_00264FD8;
extern SelMoby D_L01_00264FDC;
extern unsigned char D_L01_00264FE0;
extern short D_L01_00264FE8;
extern int D_L01_00264FEC;
extern tPAUSEMENU D_L01_003A95D8;
extern int SCRNSKINSCREEN_CurrentPlayerDummySkinForm__Fv(void);
extern void func_L01_0A3BC8(void);
extern void func_L01_0A3D38(void);
extern int SelectedSPHeroSkinID__F8PLR_TYPE(int player);
extern int PAUSEMENU_SetCurrentSelectedItem__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int item);
extern tPAUSEMENU_NODE *PAUSEMENU_GetItemNode__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int item);

void SCRNSKINSCREEN_Init__Fv(void)
{
    PLAYER *current;
    GadgetState *gadgets;
    int player;
    unsigned int i;

    D_L01_00264FE0 = 0;
    D_L01_00264FB8.node = 0;
    current = g_pActivePlayer;
    gadgets = current->gadgets;
    player = gadgets->set;
    D_L01_00264FC8 = SCRNSKINSCREEN_CurrentPlayerDummySkinForm__Fv();
    if (D_L01_00264FC8 == 4) {
        D_L01_00264FC8 = 0;
    }
    D_L01_00264FD8 = &D_L01_00264F28[D_L01_00264FC8];
    D_L01_00264FD4 = D_L01_00264FC8;
    D_L01_00264FDC.moby = 0;
    func_L01_0A3BC8();
    func_L01_0A3D38();
    D_L01_00264FDC.moby = &G_pDummySkinType->mobys[D_L01_00264FC8];
    g_pMobyForm = &G_pDummySkinType->forms[D_L01_00264FC8];
    D_L01_00264FCC = SelectedSPHeroSkinID__F8PLR_TYPE(player);
    D_L01_00264FD0 = pGV->players[player].skin;
    if (D_L01_00264FD0 == 0) {
        D_L01_00264FD0 = g_pMcpGlobals->skin;
    }
    if (D_L01_00264FCC == 0) {
        if (player == 2) {
            pGV->players[3].skin = D_L01_00264FA0[3];
        } else if (player == 3) {
            pGV->players[2].skin = D_L01_00264FA0[2];
        }
        D_L01_00264FCC = D_L01_00264FA0[D_L01_00264FC8];
    }
    PAUSEMENU_SetCurrentSelectedItem__FP10tPAUSEMENUUi(&D_L01_003A95D8, 0);
    for (i = 0; i < D_L01_003A95D8.count; i++) {
        tPAUSEMENU_NODE *node = PAUSEMENU_GetItemNode__FP10tPAUSEMENUUi(&D_L01_003A95D8, i);

        if (node->value == D_L01_00264FCC) {
            PAUSEMENU_SetCurrentSelectedItem__FP10tPAUSEMENUUi(&D_L01_003A95D8, i);
            D_L01_00264FB8.node = node;
            break;
        }
    }
    D_L01_00264FBC = 0;
    D_L01_00264FE0 = 1;
    hideSkinMoby_L01_264FB0 = 0;
    D_L01_00264FB4 = 1.0f;
    D_L01_00264FE8 = 0;
    D_L01_00264FEC = 0;
}
