/* SCRNSKILLPOINTS_Init__Fv -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the skill-points screen: positions its text window from the
 * bounding box, counts the unlocked skill bits, records the count and
 * registers the background texture target.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0CE610.c.
 */
struct tFontPrintWindowData {
    char unknown[0x20];
    unsigned int flags;
    char unknown24[0x15];
    unsigned char enabled;
};

extern struct tFontPrintWindowData D_L01_003A97F8;
typedef struct GlobalVars {
    char pad_00[0x4E0];
    unsigned char skillFlags[0x22];
} GlobalVars;

extern GlobalVars *pGV;
extern unsigned char SCRNSKILLPOINTS_vars;
extern unsigned int g_skillPointsCompleted;
extern void *D_L01_00265460;

extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, int *bounds, float offset);
extern int GetCenterX__17HUD_BoundingBox16(int *bounds);
extern int GetCenterY__17HUD_BoundingBox16(int *bounds);
extern int GetWidth__17HUD_BoundingBox16(int *bounds);
extern int GetHeight__17HUD_BoundingBox16(int *bounds);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(struct tFontPrintWindowData *w, short x,
                                                                                short y, short width,
                                                                                short height,
                                                                                unsigned int color);
extern void *GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(int slot);
extern void func_L01_0A66E0(void);
extern void BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(unsigned int a, unsigned int b, unsigned char *c);

void SCRNSKILLPOINTS_Init__Fv(void)
{
    struct tFontPrintWindowData *window;
    int bounds[4];
    short x, y, width, height;
    unsigned int count;
    unsigned int i;
    
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1D0, bounds, 0.0f);
    window = &D_L01_003A97F8;
    x = GetCenterX__17HUD_BoundingBox16(bounds);
    y = GetCenterY__17HUD_BoundingBox16(bounds);
    width = GetWidth__17HUD_BoundingBox16(bounds);
    height = GetHeight__17HUD_BoundingBox16(bounds);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_L01_003A97F8, x, y, width, height,
                                                                        0x40602020);
    window->flags |= 0x840;
    window->enabled = 0;

    count = 0;
    i = 0x18;
    do {
        unsigned char bit = 1;
        do {
            if (pGV->skillFlags[i] & bit)
                ++count;
            bit <<= 1;
        } while (bit);
        i++;
    } while (i < 0x22);
    g_skillPointsCompleted = count;
    SCRNSKILLPOINTS_vars = count;
    D_L01_00265460 = GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(1);
    func_L01_0A66E0();
    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(0, 4, 0);
}
