/* SCRNDEFAULT_Render__FPc -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the default screen text lines and the icon; the first line is
 * printed only when a caption pointer is supplied.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0BB4F0.c.
 */

extern void HUD_FontSetColor__FUi(unsigned int);
extern void HUD_FontPrintCenter__FssPCc(short, short, char *);
extern void HUD_DrawIconSimple__FUissUsUsUi(unsigned int, short, short, unsigned short, unsigned short, unsigned int);

extern char D_FE_0011E4A0[];
extern char D_FE_0011E4B8[];
extern char D_FE_0011E4D0[];
extern char D_FE_0011E500[];
extern char D_FE_0011E520[];

void SCRNDEFAULT_Render__FPc(char *param_1)
{
    HUD_FontSetColor__FUi(0xFFFFFFFFu);
    if (param_1 != 0) {
        HUD_FontPrintCenter__FssPCc(0xF0, 0x40, param_1);
    }
    HUD_FontPrintCenter__FssPCc(0xF0, 0x70, D_FE_0011E4A0);
    HUD_FontPrintCenter__FssPCc(0xF0, 0x88, D_FE_0011E4B8);
    HUD_DrawIconSimple__FUissUsUsUi(1, 0xF0, 0x54, 0x20, 0x20, 0xFFFFFFFFu);
    HUD_FontPrintCenter__FssPCc(0xF0, 0xA0, D_FE_0011E4D0);
    HUD_FontPrintCenter__FssPCc(0xF0, 0xB8, D_FE_0011E500);
    HUD_FontPrintCenter__FssPCc(0xF0, 0xD0, D_FE_0011E520);
}
