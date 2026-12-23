/* MCP_FontStringPixelLength__FPCcUi -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the width in pixels of the first characters of a string; a control
 * code takes two bytes and has no width.
 *
 * Adapted from rac-sac-decomp src/levels/shared/MCP_FontStringPixelLengthLimit__FPCcUiUi.c.
 */

struct Col {
    unsigned char a, b, c, d;
};

extern int MCP_GetFontPage__FUc(unsigned char);
extern struct Col func_FE_03F200(unsigned char idx, unsigned char sel);

unsigned short MCP_FontStringPixelLength__FPCcUi(const unsigned char *text, unsigned int count)
{
    unsigned int i;
    unsigned short width;
    int page;

    if (text == 0)
        return 0;
    width = 0;
    for (i = 0; i < count; ++i) {
        if (text[i] == 0x90) {
            ++i;
            continue;
        }
        page = MCP_GetFontPage__FUc(text[i]);
        if (page != 0)
            ++i;
        width = (unsigned short)(width + func_FE_03F200(text[i], (unsigned char)page).c);
    }
    return width;
}
