/* HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff -- 2472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the text of a window with scaled letters: blinks the color, draws the
 * background, wraps the text into lines, aligns each line and scrolls a text
 * that is higher than its window. A vertically centered window is measured
 * first with a copy that draws nothing.
 * The retail tests flag 0x400 before the scroll step although both cases move
 * the text by the same amount. It also tests for a blank inside a broken word,
 * which advances like any other letter, and prints an unlisted alignment to the
 * left with a separate copy of the call.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0ABC68.c.
 */

typedef struct tFontPrintWindowData {
    int left;
    int top;
    int right;
    int bottom;
    short marginLeft;
    short marginRight;
    char *text;
    int scroll;
    unsigned int length;
    unsigned int flags;
    unsigned char lineGap;
    unsigned char lineCount;
    short textHeight;
    unsigned int backColor;
    unsigned int blinkColor;
    int blinkPeriod;
    int blinkTimer;
    unsigned char blinkOn;
    unsigned char startCentered;
    char pad_3A[2];
    int scrollDelay;
    int endDelay;
    int scrollSpeed;
    unsigned char resetScroll;
    unsigned char scrolling;
    char pad_4A[2];
    int lastLineCount;
    unsigned char grown;
    unsigned char held;
    unsigned char measuring;
    char pad_53;
} tFontPrintWindowData;

typedef unsigned char Bool;

extern unsigned int *D_FE_000FB63C;
extern struct {
    unsigned int value;
} D_FE_000FB454;
extern unsigned char D_FE_000FB458;
extern int D_FE_000FB440;

extern int GetCenterX__17HUD_BoundingBox16(tFontPrintWindowData *window);
extern int GetHeight__17HUD_BoundingBox16(tFontPrintWindowData *window);
extern unsigned int fptoui(float x);
extern void HUD_DisableScissoring__Fv(void);
extern void HUD_SetScissoring__FP17HUD_BoundingBox16(tFontPrintWindowData *window);
extern unsigned short HUD_FontStringPixelLength__FPCcUi(char *text, unsigned int length);
extern int HUD_FontStringLength__FPCc(char *text);
extern void HUD_FontPrintLeftScaled__FssPCcff(short x, short y, char *text, float scaleX, float scaleY);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, char *text, float scaleX, float scaleY);
extern void HUD_FontPrintRightScaled__FssPCcff(short x, short y, char *text, float scaleX, float scaleY);
extern void HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(tFontPrintWindowData *window);
extern void HUD_DrawRectangleSimpleArea__FssssUi(short x, short y, short right, short bottom, unsigned int color);
extern int LOCDBASE_Utf8ToU32__FPA6_UcPUi(char *text, int *used);

static __inline__ Bool IsPaired(unsigned char c)
{
    return c == 0x92 || c == 0x93;
}

static __inline__ Bool IsWide(unsigned char c)
{
    return c == 0x90;
}

static __inline__ Bool IsEscape(unsigned char c)
{
    return c == 0x95;
}

static __inline__ Bool IsEnd(char c)
{
    return c == 0;
}

void HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(tFontPrintWindowData *window, float scaleX, float scaleY)
{
    unsigned int color;
    short left;
    short right;
    short center;
    short room;
    float y;
    unsigned int position;

    if (!window->measuring && (window->flags & 0xC) == 0xC) {
        tFontPrintWindowData copy = *window;
        unsigned int height;

        copy.measuring = 1;
        copy.flags |= 0x20;
        HUD_FontPrintWindowAreaScaledXY__FP20tFontPrintWindowDataff(&copy, scaleX, scaleY);
        height = fptoui((float)copy.lineCount * 16.0f * scaleY);
        window->scroll = ((GetHeight__17HUD_BoundingBox16(window) >> 1) - (height >> 1)) << 4;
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
        HUD_SetScissoring__FP17HUD_BoundingBox16(window);
    if (!(window->flags & 0x40)) {
        if (window->flags & 0x80)
            HUD_DrawRectangleSimpleArea__FssssUi(window->left, window->top, window->right, window->bottom, window->backColor);
        else
            HUD_DrawRectangleSimpleArea__FssssUi(window->left, window->top, window->right, window->bottom, 0x80000000);
    }
    if (window->text == 0)
        return;
    D_FE_000FB458 = 1;
    if (!(window->flags & 0x10))
        window->length = HUD_FontStringLength__FPCc(window->text);
    left = window->left + window->marginLeft;
    right = window->right - window->marginRight;
    room = right - left;
    room = room < 0 ? 16 : room;
    center = GetCenterX__17HUD_BoundingBox16(window);
    y = window->top;
    window->lineCount = 0;
    for (position = 0; position < window->length; position++) {
        int count = 0;
        float used = 0.0f;
        int done = 0;
        int feed = 0;

        do {
            int wordEnd = 0;
            int wordLength = 0;
            int wordStart = position + count;
            float width;

            do {
                unsigned char c = window->text[position + count];

                if (IsPaired(c) || IsWide(c)) {
                    count += 2;
                    wordLength += 2;
                } else if (IsEscape(c)) {
                    int size = 0;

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
                    } else if (IsEnd(letter)) {
                        wordEnd = 1;
                        done = 1;
                    } else {
                        wordLength++;
                        count++;
                    }
                }
            } while (!wordEnd);
            width = HUD_FontStringPixelLength__FPCcUi(&window->text[wordStart], wordLength) * scaleX;
            if (width > room) {
                int start = count - wordLength;
                int i = 0;
                float total;

                done = 1;
                total = used + HUD_FontStringPixelLength__FPCcUi(&window->text[wordStart], 1) * scaleX;
                while (total <= room) {
                    unsigned char c = window->text[wordStart + i];

                    if (IsPaired(c) || IsWide(c)) {
                        i += 2;
                    } else if (IsEscape(c)) {
                        int size = 0;

                        i++;
                        LOCDBASE_Utf8ToU32__FPA6_UcPUi(&window->text[position + 1], &size);
                        i += size;
                    } else {
                        char letter = c;

                        if (letter == '\n')
                            break;
                        if (letter == ' ')
                            i++;
                        else if (IsEnd(letter))
                            break;
                        else
                            i++;
                    }
                    total += HUD_FontStringPixelLength__FPCcUi(&window->text[wordStart + i], 1) * scaleX;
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
        y += (window->lineGap + 16) * scaleX;
        window->lineCount++;
        if (!(window->flags & 0x20)) {
            char last = window->text[position + count];
            float lineY;
            int align;

            window->text[position + count] = 0;
            align = (unsigned char)window->flags & 3;
            lineY = y + (window->scroll >> 4);
            if (lineY + (window->lineGap + 16) * scaleX > 0.0f && lineY - (window->lineGap + 16) * scaleX < 272.0f) {
                switch (align) {
                case 1:
                    HUD_FontPrintLeftScaled__FssPCcff(left, (int)lineY, &window->text[position], scaleX, scaleY);
                    break;
                case 0:
                    HUD_FontPrintRightScaled__FssPCcff(right, (int)lineY, &window->text[position], scaleX, scaleY);
                    break;
                case 3:
                    HUD_FontPrintCenterScaled__FssPCcff(center, (int)lineY, &window->text[position], scaleX, scaleY);
                    break;
                default:
                    HUD_FontPrintLeftScaled__FssPCcff(left, (int)(y + (window->scroll >> 4)), &window->text[position], scaleX, scaleY);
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
    window->textHeight = (int)(y + D_FE_000FB440 * scaleX) + (window->scroll >> 4);
    if (!(window->flags & 0x20))
        HUD_DisableScissoring__Fv();
    if (window->flags & 0xF00) {
        if (window->resetScroll && !(window->flags & 0x700)) {
            window->resetScroll = 0;
            if (window->startCentered)
                window->scroll = (GetHeight__17HUD_BoundingBox16(window) >> 1) << 3;
            else
                window->scroll = 0;
        }
        if (window->textHeight >= window->bottom) {
            if (!(window->flags & 0x700)) {
                window->scrolling = 1;
            } else if (!window->held && (window->flags & 0x400)) {
                /* The scroll state is kept. */
            } else if (!window->held && (window->flags & 0x200)) {
                window->scroll -= window->textHeight - window->bottom;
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
            if (window->textHeight >= window->top) {
                if (window->scrollDelay != 0 && !(window->flags & 0x100))
                    window->scrollDelay--;
                else if (window->flags & 0x400)
                    window->scroll -= window->scrollSpeed;
                else
                    window->scroll -= window->scrollSpeed;
            }
            if (window->textHeight < window->top && !(window->flags & 0x700)) {
                if (window->endDelay != 0 && --window->endDelay == 0)
                    HUD_FontPrintWindowInitAutoScroll__FP20tFontPrintWindowData(window);
            }
        }
    }
    *D_FE_000FB63C = color;
    D_FE_000FB458 = 0;
}
