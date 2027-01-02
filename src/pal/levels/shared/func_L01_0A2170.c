/* func_L01_0A2170 -- 1112 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Builds the menu of arena challenges of the level: new ones first, then the
 * won ones, then the locked ones in grey.
 */

typedef struct HUD_BoundingBox16 {
    int left;              /* 0x00 */
    int top;               /* 0x04 */
    int right;             /* 0x08 */
    int bottom;            /* 0x0C */
} HUD_BoundingBox16;

typedef struct tPAUSEMENU {
    void **items;          /* 0x00 */
    unsigned int numItems; /* 0x04 */
    char pad_08[0xC];
    unsigned int flags;    /* 0x14 */
} tPAUSEMENU;

typedef struct PauseMenuItem {
    union {
        unsigned int id;
        char *string;
    } text;                    /* 0x00 */
    char pad_04[8];
    unsigned char isString;    /* 0x0C */
    char pad_0D[0xBF];
    unsigned char unk_CC;      /* 0xCC */
    unsigned char unk_CD;      /* 0xCD */
} PauseMenuItem;

typedef struct ArenaMenuState {
    char pad_00[0xD];
    unsigned char showFirstItem; /* 0x0D */
} ArenaMenuState;

extern int G_levelId;
extern int PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(tPAUSEMENU *menu, unsigned char *buffer, unsigned int size, unsigned int flags);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(tPAUSEMENU *menu, short left, short top, short right, short bottom);
extern int PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu, unsigned int a, unsigned int b);
extern int PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(tPAUSEMENU *menu, int active, int show);
extern int PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(tPAUSEMENU *menu, unsigned int text, unsigned int id, unsigned int type, unsigned int enabled, unsigned int count, int f, unsigned int g, unsigned int h);
extern int PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern int PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(tPAUSEMENU *menu, unsigned int item, unsigned int subnode, unsigned int color, unsigned int selectedColor, unsigned int disabledColor, int blink);
extern int PAUSEMENU_SetTextUseSubnodeColor__FP10tPAUSEMENUUiUib(tPAUSEMENU *menu, unsigned int item, unsigned int subnode, int use);
extern int PAUSEMENU_SetCurrentSelectedItem__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int item);
extern PauseMenuItem *PAUSEMENU_GetItemNode__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int item);
extern unsigned int Arena_GetTotalChallengeCount__Fi(int level);
extern unsigned int Arena_GetLastLevelQuit__Fv(void);
extern unsigned int Arena_GetChallengeTitleTextIDStart__Fv(void);
extern unsigned int Arena_GetChallengeGroupTitle__FUi(unsigned int level);
extern unsigned int Arena_GetChallengesUnlockedCount__FUi(unsigned int level);
extern unsigned int Arena_GetWinCount__FUiUi(unsigned int level, unsigned int challenge);
extern int Arena_IsChallengeUnlocked__FUiUi(unsigned int level, unsigned int challenge);
extern tPAUSEMENU D_L01_003A9270;
extern ArenaMenuState D_L01_003A9260;
extern unsigned char *D_L01_00263758;
extern unsigned int D_L01_0026375C;
extern unsigned char D_L01_00263760;
extern char D_L01_00263768[];

void func_L01_0A2170(void)
{
    HUD_BoundingBox16 box;
    unsigned int numAdded = 0;
    unsigned int total = Arena_GetTotalChallengeCount__Fi(G_levelId);
    unsigned int firstItem = 0;
    unsigned int lastQuit = Arena_GetLastLevelQuit__Fv();
    unsigned int textStart = Arena_GetChallengeTitleTextIDStart__Fv();
    unsigned int selected;

    D_L01_0026375C = Arena_GetChallengeGroupTitle__FUi(G_levelId);
    D_L01_003A9260.showFirstItem = Arena_GetChallengesUnlockedCount__FUi(G_levelId) > 1;
    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(&D_L01_003A9270, D_L01_00263758, 0x2031C, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBC, &box, 0.0f);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003A9270, box.left, box.top, box.right, box.bottom);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003A9270, 0xC3, 0xC2);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003A9270, 0x40602020, 0xFFB07050);
    PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003A9270, 1, 1);

    if (D_L01_003A9260.showFirstItem) {
        PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A9270, 0x7A9, 0xFFFFFFFF, 1, 1, 0, 0, 0, 0xFFFFFFFF);
        firstItem = 1;
        numAdded = 1;
    }

    selected = firstItem;
    {
        unsigned int i;

        for (i = 0; i < total; i++) {
            if (Arena_GetWinCount__FUiUi(G_levelId, i) == 0 && Arena_IsChallengeUnlocked__FUiUi(G_levelId, i) != 0) {
                if (lastQuit == i) {
                    selected = numAdded;
                }
                PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A9270, textStart + i, i, 0, 1, 0, 0, 0, 0xFFFFFFFF);
                numAdded++;
            }
        }
    }
    {
        unsigned int i;

        for (i = 0; i < total; i++) {
            unsigned int count = Arena_GetWinCount__FUiUi(G_levelId, i);
            if (count != 0 && Arena_IsChallengeUnlocked__FUiUi(G_levelId, i) != 0) {
                if (lastQuit == i) {
                    selected = numAdded;
                }
                PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A9270, textStart + i, i, 0, 1, count, 0, 4, 0xFFFFFFFF);
                numAdded++;
            }
        }
    }
    {
        unsigned int i;

        for (i = 0; i < total; i++) {
            if (Arena_IsChallengeUnlocked__FUiUi(G_levelId, i) == 0) {
                PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A9270, textStart + i, i, 0, 0, 0, 0, 0, 0xFFFFFFFF);
            }
        }
    }

    D_L01_003A9270.flags |= 0x10;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003A9270);

    if (D_L01_00263760) {
        unsigned int i;

        for (i = 0; i < D_L01_003A9270.numItems; i++) {
            PauseMenuItem *item = PAUSEMENU_GetItemNode__FP10tPAUSEMENUUi(&D_L01_003A9270, i);
            if (item->text.id != 0x3F8) {
                if (item->text.id != 0x7A9) {
                    item->unk_CC = 0;
                    item->unk_CD = 1;
                } else {
                    item->text.string = D_L01_00263768;
                    item->isString = 1;
                }
            }
        }
    }

    if (firstItem != 0) {
        PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(&D_L01_003A9270, 0, 0, 0xFF0080FF, 0xFF0080FF, 0xFF0080FF, 0);
        PAUSEMENU_SetTextUseSubnodeColor__FP10tPAUSEMENUUiUib(&D_L01_003A9270, 0, 0, 1);
    }
    {
        unsigned int i;

        for (i = 0; i < total; i++) {
            if (Arena_IsChallengeUnlocked__FUiUi(G_levelId, i) == 0) {
                PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(&D_L01_003A9270, i + firstItem, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                PAUSEMENU_SetTextUseSubnodeColor__FP10tPAUSEMENUUiUib(&D_L01_003A9270, i + firstItem, 0, 1);
            }
        }
    }
    PAUSEMENU_SetCurrentSelectedItem__FP10tPAUSEMENUUi(&D_L01_003A9270, selected);
}
