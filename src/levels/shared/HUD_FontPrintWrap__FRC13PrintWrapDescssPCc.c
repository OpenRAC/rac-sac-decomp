/* HUD_FontPrintWrap__FRC13PrintWrapDescssPCc -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints a text that was broken into lines, centred vertically on a point.
 */

typedef struct PrintWrapDesc {
    char pad_00[0xC];
    unsigned int lineCount;         /* 0x0C */
    unsigned char start[6];         /* 0x10 */
    unsigned char length[6];        /* 0x16 */
} PrintWrapDesc;

typedef struct FontRef {
    int font;
} FontRef;

extern unsigned char D_FE_000FB458;     /* a font is selected */
extern FontRef D_FE_000FB454;                 /* the selected font */
extern int *D_FE_000FB63C;              /* the loaded fonts */

extern void *memcpy(void *dst, const void *src, unsigned int size);
extern int HUD_FontStringLength__FPCc(const char *text);
extern void HUD_FontPrintLine__FPCcss(const char *text, short x, short y);

void HUD_FontPrintWrap__FRC13PrintWrapDescssPCc(const PrintWrapDesc *desc, short x, short y, const char *text)
{
    char line[64];
    int font;
    unsigned int height;
    unsigned short top;
    unsigned int i;

    if ((short)HUD_FontStringLength__FPCc(text) != 0) {
        height = desc->lineCount * 16;
        top = y - height / 2 + 12;
        if (D_FE_000FB458) {
            font = D_FE_000FB454.font;
        } else {
            font = *D_FE_000FB63C;
        }
        D_FE_000FB454.font = font;
        for (i = 0; i < desc->lineCount; i++) {
            memcpy(line, text + desc->start[i], desc->length[i]);
            line[desc->length[i]] = 0;
            HUD_FontPrintLine__FPCcss(line, x, top + i * 16);
        }
        D_FE_000FB454.font = font;
    }
}
