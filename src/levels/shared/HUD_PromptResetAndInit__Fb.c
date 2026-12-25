/* HUD_PromptResetAndInit__Fb -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the current prompt and sets the prompt window up again with its default
 * box, position and colour. The text of the window is cleared twice, before and
 * after its defaults are set.
 */

typedef struct HUD_BoundingBox16 {
    int left;
    int top;
    int right;
    int bottom;
} HUD_BoundingBox16;

typedef struct tFontPrintWindowData {
    char pad_00[0x14];
    const char *text;           /* 0x14 */
} tFontPrintWindowData;

extern short D_L01_0025CBEC;
extern short D_L01_0025CBEE;
extern int D_L01_0025CBF4;
extern const char *D_L01_0025CC08;
extern tFontPrintWindowData D_L01_003A2F60;

extern void HUD_PromptTerminate__Fb(int silent);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(tFontPrintWindowData *window, short x, short y, short width, short height, unsigned int color);

void HUD_PromptResetAndInit__Fb(int silent)
{
    HUD_BoundingBox16 box;

    HUD_PromptTerminate__Fb(silent);
    D_L01_0025CBEC = 0xEF;
    D_L01_0025CBEE = 0x87;
    D_L01_0025CBF4 = 2;
    D_L01_0025CC08 = 0;
    D_L01_003A2F60.text = 0;
    box.left = 0x77;
    box.right = 0x167;
    box.top = 0x43;
    box.bottom = 0xCB;
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(&D_L01_003A2F60,
        GetCenterX__17HUD_BoundingBox16(&box), GetCenterY__17HUD_BoundingBox16(&box),
        GetWidth__17HUD_BoundingBox16(&box), GetHeight__17HUD_BoundingBox16(&box), 0x40602020);
    D_L01_003A2F60.text = 0;
}
