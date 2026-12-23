/* func_FE_03ED28 -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Describes a character of one of the two fonts: its cell in the 16 by 16
 * texture, and the two metrics of its entry in the font table.
 */

/* Where a character lies in the font texture, and its metrics. */
typedef struct GlyphInfo {
    unsigned char u;                        /* 0x00 */
    unsigned char v;                        /* 0x01 */
    unsigned char width;                    /* 0x02 */
    unsigned char offset;                   /* 0x03 */
} GlyphInfo;

typedef struct McpGlobals {
    char pad_000[0x1C8];
    GlyphInfo *smallFont;                   /* 0x1C8 */
    GlyphInfo *largeFont;                   /* 0x1CC */
} McpGlobals;

typedef struct McpGlobalsRef { McpGlobals *instance; } McpGlobalsRef;

extern McpGlobalsRef g_pMcpGlobals;

GlyphInfo func_FE_03ED28(unsigned char character, unsigned char font)
{
    GlyphInfo info;
    GlyphInfo result;

    info.u = character << 4;
    info.v = character & 0xF0;
    switch (font) {
    case 0:
        info.width = g_pMcpGlobals.instance->smallFont[character].width;
        info.offset = g_pMcpGlobals.instance->smallFont[character].offset;
        break;
    case 1:
        info.width = g_pMcpGlobals.instance->largeFont[character].width;
        info.offset = g_pMcpGlobals.instance->largeFont[character].offset;
        break;
    }
    result = info;
    return result;
}
