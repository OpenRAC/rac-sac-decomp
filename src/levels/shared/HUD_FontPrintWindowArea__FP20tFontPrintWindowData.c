/* HUD_FontPrintWindowArea__FP20tFontPrintWindowData -- 2188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a text window: blinks the font colour, draws the background, wraps the
 * text into lines at blanks and line feeds, breaks a word wider than the
 * window, prints each visible line at its alignment and advances the scrolling.
 * A window centred in height is first laid out on a copy to count its lines.
 * The retail tests flag 0x400 before the scroll step although both cases move
 * the text by the same amount. It also tests for a blank inside a broken word,
 * which advances like any other letter, and prints an unlisted alignment to the
 * left with a separate copy of the call.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0AB500.c.
 */

typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} HUD_BoundingBox16;

typedef struct {
    HUD_BoundingBox16 box;       /* 0x00 */
    short marginLeft;            /* 0x10 */
    short marginRight;           /* 0x12 */
    char *text;                  /* 0x14 */
    int scroll;                  /* 0x18 */
    unsigned int length;         /* 0x1C */
    unsigned int flags;          /* 0x20 */
    unsigned char lineGap;       /* 0x24 */
    unsigned char lineCount;     /* 0x25 */
    short textHeight;            /* 0x26 */
    unsigned int backColor;      /* 0x28 */
    unsigned int blinkColor;     /* 0x2C */
    int blinkPeriod;             /* 0x30 */
    int blinkTimer;              /* 0x34 */
    unsigned char blinkOn;       /* 0x38 */
    unsigned char autoScroll;    /* 0x39 */
    char pad_3A[2];
    int scrollDelay;             /* 0x3C */
    int endDelay;                /* 0x40 */
    int scrollSpeed;             /* 0x44 */
    unsigned char resetScroll;   /* 0x48 */
    unsigned char scrolling;     /* 0x49 */
    char pad_4A[2];
    int lastLineCount;           /* 0x4C */
    unsigned char grown;         /* 0x50 */
    unsigned char held;          /* 0x51 */
    unsigned char measuring;     /* 0x52 */
    char pad_53;
} tFontPrintWindowData;

extern unsigned int *D_FE_000FB63C;
extern struct {
    unsigned int value;
} D_FE_000FB454;
extern unsigned char D_FE_000FB458;
extern int D_FE_000FB440;

extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int GetHeight__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_SetScissoring__FP17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern void HUD_DisableScissoring__Fv(void);
extern unsigned short HUD_FontStringPixelLength__FPCcUi(const char *text, unsigned int length);
extern int HUD_FontStringLength__FPCc(const char *text);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintCenter__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintRight__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);
extern int LOCDBASE_Utf8ToU32__FPA6_UcPUi(const char *text, unsigned int *used);

static __inline__ int IsCode(unsigned char c, int code)
{
    return c == code;
}

static __inline__ int IsBelowTop(int y, int gap)
{
    return y + gap > 0;
}

static __inline__ int IsAboveBottom(int y, int gap)
{
    return y - gap < 272;
}

void HUD_FontPrintWindowArea__FP20tFontPrintWindowData(tFontPrintWindowData *window)
{
    unsigned int color;
    short left;
    short right;
    short center;
    short room;
    short y;
    unsigned int position;

    if (!window->measuring && (window->flags & 0xC) == 0xC) {
        tFontPrintWindowData copy = *window;
        unsigned int linesHeight;

        copy.measuring = 1;
        copy.flags |= 0x20;
        HUD_FontPrintWindowArea__FP20tFontPrintWindowData(&copy);
        linesHeight = copy.lineCount * 16;
        window->scroll = ((GetHeight__17HUD_BoundingBox16(&window->box) >> 1) - (linesHeight >> 1)) << 4;
    }
    color = *D_FE_000FB63C;
    D_FE_000FB454.value = color;
    if (window->flags & 0x1000) {
        if (window->blinkTimer == 0 || --window->blinkTimer == 0) {
            window->blinkTimer = window->blinkPeriod;
            window->blinkOn ^= 1;
        }
        *D_FE_000FB63C = window->blinkOn ? window->blinkColor : color;
    }
    if (!(window->flags & 0x20))
        HUD_SetScissoring__FP17HUD_BoundingBox16(&window->box);
    if (!(window->flags & 0x40)) {
        if (window->flags & 0x80)
            HUD_DrawRectangleSimpleArea__FssssUi(window->box.left, window->box.top, window->box.right, window->box.bottom, window->backColor);
        else
            HUD_DrawRectangleSimpleArea__FssssUi(window->box.left, window->box.top, window->box.right, window->box.bottom, 0x80000000);
    }
    if (window->text == 0)
        return;
    D_FE_000FB458 = 1;
    if (!(window->flags & 0x10))
        window->length = HUD_FontStringLength__FPCc(window->text);
    left = window->box.left + window->marginLeft;
    right = window->box.right - window->marginRight;
    room = right - left;
    room = room < 0 ? 16 : room;
    center = GetCenterX__17HUD_BoundingBox16(&window->box);
    y = window->box.top;
    window->lineCount = 0;
    for (position = 0; position < window->length; position++) {
        int count = 0;
        short used = 0;
        int done = 0;
        int feed = 0;

        do {
            int wordEnd = 0;
            int wordLength = 0;
            int wordStart = position + count;
            int width;

            do {
                unsigned char c = window->text[position + count];

                if (c == 0x92 || c == 0x93 || IsCode(c, 0x90)) {
                    count += 2;
                    wordLength += 2;
                } else if (IsCode(c, 0x95)) {
                    unsigned int size = 0;

                    count++;
                    wordLength++;
                    LOCDBASE_Utf8ToU32__FPA6_UcPUi(&window->text[position + 1], &size);
                    count += size;
                    wordLength += size;
                } else {
                    char letter = c;

                    if (letter == '\n') {
                        count++;
                        wordLength++;
                        feed = 1;
                        wordEnd = 1;
                    } else if (letter == ' ') {
                        wordEnd = 1;
                        count++;
                        wordLength++;
                    } else if (letter == 0) {
                        wordEnd = 1;
                        done = 1;
                    } else {
                        wordLength++;
                        count++;
                    }
                }
            } while (!wordEnd);
            width = HUD_FontStringPixelLength__FPCcUi(&window->text[wordStart], wordLength);
            if (width > room) {
                int start = count - wordLength;
                int i;
                unsigned int total;

                done = 1;
                total = used + HUD_FontStringPixelLength__FPCcUi(&window->text[wordStart], 1);
                i = 0;
                while (total <= (unsigned short)room) {
                    unsigned char c = window->text[wordStart + i];

                    if (c == 0x92 || c == 0x93 || IsCode(c, 0x90)) {
                        i += 2;
                    } else if (IsCode(c, 0x95)) {
                        unsigned int size = 0;

                        i++;
                        LOCDBASE_Utf8ToU32__FPA6_UcPUi(&window->text[position + 1], &size);
                        i += size;
                    } else {
                        char letter = c;

                        if (letter == '\n')
                            break;
                        if (letter == ' ')
                            i++;
                        else if (letter == 0)
                            break;
                        else
                            i++;
                    }
                    total += HUD_FontStringPixelLength__FPCcUi(&window->text[wordStart + i], 1);
                }
                count = start + i;
            } else if (feed) {
                done = 1;
                if (used + width > room)
                    count -= wordLength;
            } else if (used + width <= room) {
                used += width;
            } else {
                count -= wordLength;
                done = 1;
            }
        } while (!done);
        y += window->lineGap + 16;
        window->lineCount++;
        if (!(window->flags & 0x20)) {
            char last = window->text[position + count];
            int lineY;
            int align;

            window->text[position + count] = 0;
            align = (unsigned char)window->flags & 3;
            lineY = y + (window->scroll >> 4);
            if (IsBelowTop(lineY + 16, window->lineGap) && IsAboveBottom(lineY - 16, window->lineGap)) {
                switch (align) {
                case 1:
                    HUD_FontPrintLeft__FssPCc(left, lineY, &window->text[position]);
                    break;
                case 0:
                    HUD_FontPrintRight__FssPCc(right, lineY, &window->text[position]);
                    break;
                case 3:
                    HUD_FontPrintCenter__FssPCc(center, lineY, &window->text[position]);
                    break;
                default:
                    HUD_FontPrintLeft__FssPCc(left, y + (window->scroll >> 4), &window->text[position]);
                    break;
                }
            }
            window->text[position + count] = last;
        }
        if (count > 0)
            count--;
        position += count;
    }
    if (!window->held && window->lastLineCount != window->lineCount) {
        window->lastLineCount = window->lineCount;
        window->grown = 1;
    }
    window->textHeight = y + D_FE_000FB440 + (window->scroll >> 4);
    if (!(window->flags & 0x20))
        HUD_DisableScissoring__Fv();
    if (window->flags & 0xF00) {
        if (window->resetScroll && !(window->flags & 0x700)) {
            window->resetScroll = 0;
            if (window->autoScroll)
                window->scroll = (GetHeight__17HUD_BoundingBox16(&window->box) >> 1) << 3;
            else
                window->scroll = 0;
        }
        if (window->textHeight >= window->box.bottom) {
            if (!(window->flags & 0x700)) {
                window->scrolling = 1;
            } else if (!window->held && (window->flags & 0x400)) {
                /* The scroll state is kept. */
            } else if (!window->held && (window->flags & 0x200)) {
                window->scroll -= window->textHeight - window->box.bottom;
                window->scrolling = 0;
                window->grown = 0;
            } else {
                window->scrolling = !window->held && window->grown;
            }
        } else if (window->flags & 0x700) {
            window->scrolling = 0;
            window->grown = 0;
        }
        if (window->scrolling) {
            if (window->textHeight >= window->box.top) {
                if (window->scrollDelay != 0 && !(window->flags & 0x100))
                    window->scrollDelay--;
                else if (window->flags & 0x400)
                    window->scroll -= window->scrollSpeed;
                else
                    window->scroll -= window->scrollSpeed;
            }
            if (window->textHeight < window->box.top && !(window->flags & 0x700)) {
                if (window->endDelay != 0 && --window->endDelay == 0)
                    HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(window);
            }
        }
    }
    *D_FE_000FB63C = color;
    D_FE_000FB458 = 0;
}
