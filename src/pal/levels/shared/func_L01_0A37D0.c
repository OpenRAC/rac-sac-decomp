/* func_L01_0A37D0 -- 584 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts the skill points won, then fills the menu of the cheats they unlock: each one with
 * its name, or a placeholder while it is locked, and the number of points it needs.
 *
 * Adapted from rac-sac-decomp src/levels/shared/func_L01_09D018.c.
 */

typedef struct tPAUSEMENU {
    char pad_00[4];
    unsigned int numItems;          /* 0x04 */
    char pad_08[0xC];
    unsigned int flags;             /* 0x14 */
} tPAUSEMENU;

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct CheatInfo {
    int text;                       /* 0x00 */
    int points;                     /* 0x04 */
    char pad_08[8];
} CheatInfo;

typedef struct GlobalVars {
    char pad_000[0x4E0];
    unsigned char flags[0x100];     /* 0x4E0 */
} GlobalVars;

extern GlobalVars *pGV;
extern int g_skillPointsCompleted;
extern tPAUSEMENU D_L01_003A9500;
extern unsigned char *D_L01_00263DE8;
extern char D_L01_003A95A8[11][4];
extern CheatInfo D_L01_002A1350[];
extern char D_L01_0029FB70[];

extern void PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(tPAUSEMENU *menu,
                                                                 unsigned char *buffer,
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
extern int PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(tPAUSEMENU *menu, int active,
                                                                      int shown);
extern int PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern unsigned int GetUsrData__Fi(int id);
extern int PAUSEMENU_BeginAddItem__FP10tPAUSEMENUUiUiUiUi(tPAUSEMENU *menu, unsigned int data,
                                                          unsigned int value, unsigned int icon,
                                                          unsigned int extra);
extern int PAUSEMENU_AddSubNode__FP10tPAUSEMENUUibUiUiUi23ePAUSEMENU_TEXT_JUSTIFYUi(
    tPAUSEMENU *menu, unsigned int text, int isString, unsigned int font, unsigned int box,
    unsigned int selectedBox, int justify, unsigned int color);
extern int PAUSEMENU_EndAddItem__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern void *memset(void *dst, int value, unsigned int size);
extern int sprintf(char *out, const char *format, ...);
extern void func_L01_0A3A18(void);

/* Number of flags set in the bytes that hold the skill points. */
static __inline__ int CountSkillPoints(const GlobalVars *vars)
{
    int count = 0;
    unsigned int i;

    for (i = 24; i < 34; i++) {
        unsigned char bit;

        for (bit = 1; bit != 0; bit <<= 1) {
            if (vars->flags[i] & bit)
                count++;
        }
    }
    return count;
}

void func_L01_0A37D0(void)
{
    HUD_BoundingBox16 box;
    int count;
    unsigned int i;

    memset(D_L01_003A95A8, 0, sizeof(D_L01_003A95A8));
    count = CountSkillPoints(pGV);
    g_skillPointsCompleted = count;
    PAUSEMENU_BeginAddingMenuItems__FP10tPAUSEMENUPUcUiUi(&D_L01_003A9500, D_L01_00263DE8, 0x2031C, 0);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xA7, &box, 0.0f);
    PAUSEMENU_SetScreenLimits__FP10tPAUSEMENUssss(&D_L01_003A9500, box.left, box.top, box.right,
                                                  box.bottom);
    PAUSEMENU_SetCurrentBoxes__FP10tPAUSEMENUUiUi(&D_L01_003A9500, 0xA9, 0xFFFFFFFF);
    PAUSEMENU_SetScrollingItemSeparatorColors__FP10tPAUSEMENUUiUi(&D_L01_003A9500, 0x40602020,
                                                                  0xFFB07050);

    for (i = 0; i < 11; i++) {
        CheatInfo *cheat = &D_L01_002A1350[i];
        char *points = D_L01_003A95A8[i];

        PAUSEMENU_SetCurrentActiveAndShowStatus__FP10tPAUSEMENUbT1(&D_L01_003A9500, 1, 1);
        PAUSEMENU_BeginAddItem__FP10tPAUSEMENUUiUiUiUi(&D_L01_003A9500,
                                                       GetUsrData__Fi(cheat->text + 0x10), 0, 0, 0);
        PAUSEMENU_AddSubNode__FP10tPAUSEMENUUibUiUiUi23ePAUSEMENU_TEXT_JUSTIFYUi(
            &D_L01_003A9500, count < cheat->points ? 0x787 : cheat->text, 0, 0, 0xA9, 0xFFFFFFFF, 0,
            0xFFFFFFFF);
        sprintf(points, D_L01_0029FB70, cheat->points);
        PAUSEMENU_AddSubNode__FP10tPAUSEMENUUibUiUiUi23ePAUSEMENU_TEXT_JUSTIFYUi(
            &D_L01_003A9500, (unsigned int)points, 1, 0, 0xA8, 0xFFFFFFFF, 2, 0xFFFFFFFF);
        PAUSEMENU_EndAddItem__FP10tPAUSEMENU(&D_L01_003A9500);
    }
    D_L01_003A9500.flags |= 0x14;
    PAUSEMENU_EndAddingMenuItems__FP10tPAUSEMENU(&D_L01_003A9500);
    func_L01_0A3A18();
}
