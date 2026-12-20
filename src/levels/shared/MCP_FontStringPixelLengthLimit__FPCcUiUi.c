/* MCP_FontStringPixelLengthLimit__FPCcUiUi -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks a font string accumulating its pixel width, stopping early once the
 * running width exceeds the limit; returns the index where it stopped, or
 * the count when the whole string fits.
 *
 * Adapted from rac5-sm-decomp src/boot/MCP_FontStringPixelLength__FPCcUi.c.
 */

struct Col {
    unsigned char a, b, c, d;
};

extern int MCP_GetFontPage__FUc(unsigned char);
extern struct Col func_FE_03F200(unsigned char idx, unsigned char sel);

unsigned short MCP_FontStringPixelLengthLimit__FPCcUiUi(const unsigned char *text, unsigned int count, unsigned int limit)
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
        if (limit < width)
            return (unsigned short)i;
    }
    return (unsigned short)count;
}
