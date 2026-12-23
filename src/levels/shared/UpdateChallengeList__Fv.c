/* UpdateChallengeList__Fv -- 500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the challenge menu with the labels of the challenges that belong to the
 * mission selected in the parent menu, and returns how many there are.
 */

typedef struct tMISSION {
    char pad_00[0x30];
    int level;                      /* 0x30 */
    char pad_34[4];
    int nameId;                     /* 0x38 */
} tMISSION;

typedef struct PauseMenuItem {
    char pad_00[0xD0];
    tMISSION *mission;              /* 0xD0 */
} PauseMenuItem;

typedef struct tPAUSEMENU {
    char pad_00[0x14];
    unsigned int flags;             /* 0x14 */
    char pad_18[4];
    unsigned int cursorColor;       /* 0x1C */
    unsigned int unk_20;            /* 0x20 */
    char pad_24[0x54];
    int unk_78;                     /* 0x78 */
    int unk_7C;                     /* 0x7C */
} tPAUSEMENU;

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

extern tPAUSEMENU D_L01_003A63F8;
extern tPAUSEMENU D_L01_003A64A0;
extern unsigned char D_L01_00262320;
extern unsigned char D_L01_0025EF04;
extern char D_L01_00260F20[];

extern void *memset(void *dst, int value, unsigned int size);
extern PauseMenuItem *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern int MISSION_GetSortedMissionList__FPP8tMISSIONiUib(tMISSION **list, int level,
                                                          unsigned int count, int flag);
extern int MISSION_CollectChallengeLabels__FPUiib(unsigned int *labels, int level, int flag);
extern int PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPcUiUi(tPAUSEMENU *menu, char *buffer,
                                                                unsigned int size,
                                                                unsigned int flags);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget,
                                                        HUD_BoundingBox16 *box, float time);
extern int PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(tPAUSEMENU *menu, short left, short top,
                                                         short right, short bottom);
extern int PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu, unsigned int box,
                                                         unsigned int selectedBox);
extern int PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(tPAUSEMENU *menu,
                                                                         unsigned int top,
                                                                         unsigned int bottom);
extern int PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(
    tPAUSEMENU *menu, unsigned int text, unsigned int value, unsigned int icon, unsigned int x,
    unsigned int y, int wrap, unsigned int font, unsigned int color);
extern int PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(tPAUSEMENU *menu);

int UpdateChallengeList__Fv(void)
{
    unsigned int labels[10];
    HUD_BoundingBox16 box;
    tMISSION *first;
    tMISSION *mission;
    int level;
    int count;
    int added;
    int i;

    mission = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A63F8)->mission;
    level = mission->level;
    D_L01_00262320 = 0;
    first = 0;
    if (MISSION_GetSortedMissionList__FPP8tMISSIONiUib(&first, mission->level, 4, 0) != 0) {
        if (first->level == 4 && mission->nameId == 0x15E2) {
            D_L01_0025EF04 = 0;
            return 0;
        }

        memset(labels, 0, sizeof(labels));
        count = MISSION_CollectChallengeLabels__FPUiib(labels, level, 1);

        PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPcUiUi(&D_L01_003A64A0, D_L01_00260F20, 0x1400, 0);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xC8, &box, 0.0f);
        PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003A64A0, box.left, box.top, box.right,
                                                      box.bottom);
        PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003A64A0, 0xCA, 0);
        PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003A64A0, 0x40602020, 0xFFB07050);
        D_L01_003A64A0.unk_78 = 0;
        D_L01_003A64A0.unk_7C = 0;
        D_L01_003A64A0.cursorColor = 0xFF0000;
        D_L01_003A64A0.unk_20 = 0xFFFF;

        if (count != 0) {
            added = 0;
            for (i = 0; added != count; i++) {
                if (labels[i] != 0) {
                    added++;
                    PAUSEMENU_AddItem__FP10tPAUSEMENUUiUiUiUiUibUiUi(&D_L01_003A64A0, labels[i], 0, 0, 0, 0,
                                                                     0, 0, 0xFFFFFFFF);
                }
            }
        } else {
            D_L01_00262320 = 1;
        }
        D_L01_003A64A0.flags |= 0x14;
        PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003A64A0);
        D_L01_0025EF04 = 1;
    } else {
        D_L01_0025EF04 = 0;
        return 0;
    }
    return count;
}
