/* HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc -- 628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks a text into lines that fit a width, at the spaces, and records the start and the length of
 * each line and the width of the widest one. At the end of the text the retail code measures the
 * line a second time, even when it fits and has not changed.
 */

typedef struct PrintWrapDesc {
    char pad_00[4];
    int width;                      /* 0x04: of the widest line */
    char pad_08[4];
    unsigned int lineCount;         /* 0x0C */
    unsigned char start[6];         /* 0x10 */
    unsigned char length[6];        /* 0x16 */
} PrintWrapDesc;

extern int HUD_FontStringLength__FPCc(const char *text);
extern int HUD_FontStringPixelLength__FPCc(const char *text);

void HUD_PreCalcPrintWrap__FR13PrintWrapDescUsPc(PrintWrapDesc *desc, unsigned short maxWidth, char *text)
{
    char line[256];
    short length;
    short start;
    short pos;
    short used;
    short end;                      /* of the last word that fits */
    short width;
    char after;                     /* what follows the word in the line: the end or a space */

    desc->lineCount = 0;
    desc->width = 0;
    length = HUD_FontStringLength__FPCc(text);
    if (length != 0) {
        start = 0;
        pos = 0;
        used = 0;
        for (end = 0; end < length;) {
            while ((text[pos] != ' ' || pos == 0) && text[pos] != 0) {
                used = pos - start;
                line[used] = text[pos];
                pos++;
            }
            used++;
            after = 0;
            line[used] = after;
            width = HUD_FontStringPixelLength__FPCc(line);
            if (pos >= length) {
                if (width >= maxWidth) {
                    int size = end - start;

                    line[size] = 0;
                    desc->start[desc->lineCount] = start;
                    desc->length[desc->lineCount] = size;
                    desc->lineCount++;
                    end++;
                    pos = end;
                    start = end;
                } else {
                    desc->start[desc->lineCount] = start;
                    desc->length[desc->lineCount] = pos - start;
                    desc->lineCount++;
                    end = pos;
                }
                width = HUD_FontStringPixelLength__FPCc(line);
                if ((short)desc->width < width) {
                    desc->width = width;
                }
            } else if (width >= maxWidth) {
                int size = end - start;

                line[size] = 0;
                width = HUD_FontStringPixelLength__FPCc(line);
                if ((short)desc->width < width) {
                    desc->width = width;
                }
                desc->start[desc->lineCount] = start;
                desc->length[desc->lineCount] = size;
                desc->lineCount++;
                end++;
                pos = end;
                start = end;
            } else {
                end = pos;
                pos++;
                after = ' ';
                line[used] = after;
            }
        }
    }
}
