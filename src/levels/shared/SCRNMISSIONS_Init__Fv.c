/* SCRNMISSIONS_Init__Fv -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens the missions screen: clears the mission list, lays out the title and
 * description windows and registers the text files that are streamed into them.
 */

typedef struct HUD_BoundingBox16 {
    int left, top, right, bottom;
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    char pad_00[0x20];
    unsigned int flags;             /* 0x20 */
    char pad_24[0x15];
    unsigned char autoScroll;       /* 0x39 */
    char pad_3A[0x1E];
} tFontPrintWindowData;

extern struct Mission *pMissionBuffer[];
extern tFontPrintWindowData D_L01_003A6A38;
extern tFontPrintWindowData D_L01_003A6A90;
extern void *D_L01_0026305C;

extern void *memset(void *dst, int value, unsigned int size);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);
extern int BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(unsigned int target, unsigned int file, unsigned char *buffer);
extern void *GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(int slot);
extern void func_L01_09DC50(void);

void SCRNMISSIONS_Init__Fv(void)
{
    HUD_BoundingBox16 box;

    memset(pMissionBuffer, 0, 0x2000);
    HUDSOUND_Play__F9eHUDSOUND(6);

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1AB, &box, 0.0f);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_L01_003A6A38,
        GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
        GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box), 0x40602020);
    D_L01_003A6A38.flags |= 0x840;
    D_L01_003A6A38.autoScroll = 0;

    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x1A8, &box, 0.0f);
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_L01_003A6A90,
        GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
        GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box), 0);
    D_L01_003A6A90.flags |= 0x4F;

    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(0, 8, 0);
    BACKG_TEXTSTREAMER_RegisterTarget__FUiUiPUc(1, 9, 0);
    D_L01_0026305C = GAMEMAP_GetMapBuffer__F19eGAMEMAP_SLOTBUFFER(1);
    func_L01_09DC50();
}
