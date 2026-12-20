/* HUD_DebugScreens_Render__Fv -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the debug screen overlay: the screen box, and the screen name and
 * counters when the screen id matches the expected value.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0A8B40.c.
 */
extern int D_FE_000FB644;
extern unsigned int D_FE_000FB648;
extern char D_FE_0011E338[];
extern char D_FE_0011E348[];
extern char D_FE_0011E358[];
extern char D_FE_0011E370[];
extern int sprintf(char *buf, const char *fmt, ...);
extern void HUD_DrawScreen__FUiUif(unsigned int a, unsigned int b, float c);
extern int HUD_GetNumberOfScreens__Fv(void);
extern void HUD_DrawRectangleSimpleArea__FssssUi(short a, short b, short c, short d, unsigned int e);
extern void HUD_FontSetColor__FUi(unsigned int v);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *s);
extern char *HUD_GetScreenName__FUi(int v);

void HUD_DebugScreens_Render__Fv(void)
{
    char buf[256];

    HUD_DrawScreen__FUiUif(D_FE_000FB644, 0xFFFFFFFF, 0.0f);
    if (HUD_GetNumberOfScreens__Fv() != 0) {
        if (D_FE_000FB648 == 0xE0FFFFFF) {
            HUD_DrawRectangleSimpleArea__FssssUi(0x10, 0xB8, 0x1C0, 0xF8, 0x40000000);
            HUD_FontSetColor__FUi(D_FE_000FB648);
            sprintf(buf, D_FE_0011E338, D_FE_000FB644);
            HUD_FontPrintLeft__FssPCc(0x20, 0xC8, buf);
            sprintf(buf, D_FE_0011E348, HUD_GetScreenName__FUi(D_FE_000FB644));
            HUD_FontPrintLeft__FssPCc(0x20, 0xD8, buf);
            sprintf(buf, D_FE_0011E358, HUD_GetNumberOfScreens__Fv());
            HUD_FontPrintLeft__FssPCc(0x20, 0xE8, buf);
        }
    } else {
        HUD_DrawRectangleSimpleArea__FssssUi(0x10, 0xB8, 0x1C0, 0xF8, 0x40000000);
        HUD_FontPrintLeft__FssPCc(0x20, 0xC8, D_FE_0011E370);
    }
}
