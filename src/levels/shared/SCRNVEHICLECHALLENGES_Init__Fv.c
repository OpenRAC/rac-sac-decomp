/* SCRNVEHICLECHALLENGES_Init__Fv -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the vehicle challenge screen: selects the challenges of the current level,
 * lays out the text window, prepares the texture streaming buffer and puts the
 * menu cursor on the first section that makes sense.
 */

typedef struct tFontPrintWindowData {
    char pad_00[0x20];
    unsigned int flags;             /* 0x20 */
    char pad_24[0x39 - 0x24];
    unsigned char autoScroll;       /* 0x39 */
} tFontPrintWindowData;

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x0 */
    int top;                        /* 0x4 */
    int right;                      /* 0x8 */
    int bottom;                     /* 0xC */
} HUD_BoundingBox16;

/* The challenge menu of one level. */
typedef struct ChallengeLevelInfo {
    int levelId;                    /* 0x00 */
    char pad_04[0x14];
} ChallengeLevelInfo;

struct tPAUSEMENU;

extern int G_levelId;
extern ChallengeLevelInfo D_L01_002A1400[3];
extern ChallengeLevelInfo *D_L01_00268368;
extern tFontPrintWindowData D_L01_003AA428;
extern void *D_L01_00268364;
extern struct tPAUSEMENU D_L01_003AA380;

extern void HUD_PromptResetAndInit__Fb(int value);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern void *GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(int slot);
extern int BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(unsigned int target, unsigned int count, unsigned char *offset);
extern void *memset(void *dst, int value, unsigned int size);
extern void func_L01_0AF198(void);
extern int VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(unsigned int section, unsigned int level);
extern int PAUSEMENU_SetCurrentSelectedItem__FP10tPAUSEMENUUi(struct tPAUSEMENU *menu, unsigned int index);

void SCRNVEHICLECHALLENGES_Init__Fv(void)
{
    HUD_BoundingBox16 box;
    tFontPrintWindowData *window;
    short x;
    short y;
    short width;
    unsigned int i;

    HUD_PromptResetAndInit__Fb(0);
    HUDSOUND_Play__F9eHUDSOUND(6);
    for (i = 0; i < 3; i++) {
        if (D_L01_002A1400[i].levelId == G_levelId) {
            D_L01_00268368 = &D_L01_002A1400[i];
            break;
        }
    }
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0xBA, &box, 0.0f);
    window = &D_L01_003AA428;
    x = GetCenterX__17HUD_BoundingBox16(&box);
    y = GetCenterY__17HUD_BoundingBox16(&box);
    width = GetWidth__17HUD_BoundingBox16(&box);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(window, x, y, width, (short)GetHeight__17HUD_BoundingBox16(&box), 0x40602020);
    window->flags |= 0x840;
    window->autoScroll = 0;
    D_L01_00268364 = GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(1);
    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(0, 3, 0);
    memset(D_L01_00268364, 0, 0x20000);
    func_L01_0AF198();
    if (VehicleChallengeGlobal_GetSectionPlayedCount__FUiUi(0, G_levelId))
        PAUSEMENU_SetCurrentSelectedItem__FP10tPAUSEMENUUi(&D_L01_003AA380, 1);
    else
        PAUSEMENU_SetCurrentSelectedItem__FP10tPAUSEMENUUi(&D_L01_003AA380, 0);
}
