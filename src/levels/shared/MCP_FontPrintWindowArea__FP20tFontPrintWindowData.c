/* MCP_FontPrintWindowArea__FP20tFontPrintWindowData -- 1088 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the text of a window, broken into centred lines that fit between its margins.
 * Draws the background first when the window has one, skips the lines outside the screen,
 * and notes the number of lines and the bottom of the text in the window.
 *
 * The limit on the middle of the window at the end is ours: nothing reads the middle. The retail code
 * works it out and stores it on the stack without loading it again, which shows that it had a use there,
 * not which one.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/MCP_FontPrintWindowArea__FP20tFontPrintWindowData.c.
 */

typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} HUD_BoundingBox16;

typedef struct {
    HUD_BoundingBox16 bounds;
    short left_margin;
    short right_margin;
    char *text;
    int vertical_offset;
    unsigned int text_length;
    unsigned int flags;
    unsigned char line_extra_height;
    unsigned char line_count;
    short end_y;
    unsigned int background_color;
    char unknown_2c[0x20];
    int previous_line_count;
    unsigned char line_count_changed;
    unsigned char suppress_line_count_update;
} FontPrintWindowData;

extern short D_FE_00107E88;
extern void MCP_DrawRectangleSimpleArea__FssssUi(short, short, short, short, unsigned int);
extern int MCP_FontStringLength__FPCc(const char *);
extern int GetCenterX__17HUD_BoundingBox16(HUD_BoundingBox16 *);
extern unsigned short MCP_FontStringPixelLength__FPCcUi(const char *, unsigned int);
extern int MCPFONT_FontStringPixelLength__FPCc(const char *);
extern void MCPFONT_FontPrintCenterScaled__FssPCcff(short, short, const char *, float, float);

void MCP_FontPrintWindowArea__FP20tFontPrintWindowData(FontPrintWindowData *window)
{
    unsigned int start;
    short left;
    short right;
    short width;
    short center;
    short y;

    if (!(window->flags & 0x40)) {
        if (window->flags & 0x80)
            MCP_DrawRectangleSimpleArea__FssssUi(window->bounds.left, window->bounds.top, window->bounds.right,
            window->bounds.bottom, window->background_color);
        else
            MCP_DrawRectangleSimpleArea__FssssUi(window->bounds.left, window->bounds.top, window->bounds.right,
            window->bounds.bottom, 0x80000000);
    }
    if (!window->text)
        return;
    if (!(window->flags & 0x10))
        window->text_length = MCP_FontStringLength__FPCc(window->text);
    start = 0;
    left = window->bounds.left + window->left_margin;
    right = window->bounds.right - window->right_margin;
    width = right - left;
    width = width < 0 ? 16 : width;
    center = GetCenterX__17HUD_BoundingBox16(&window->bounds);
    y = window->bounds.top;
    window->line_count = 0;

    while (start < window->text_length) {
        int newline = 0;
        int length = 0;
        int line_width = 0;
        int line_done = 0;
        char saved;

        do {
            int word_done = 0;
            int word_length = 0;
            int word_start = start + length;
            int word_width;

            do {
                int c = (unsigned char)window->text[start + length];

                if (c == 0x90) {
                    length += 2;
                    word_length++;
                } else if ((char)c == '\n') {
                    length++;
                    newline = 1;
                    word_done = 1;
                    word_length++;
                } else if ((char)c == ' ') {
                    word_done = 1;
                    length++;
                    word_length++;
                } else if ((char)c == 0) {
                    word_done = 1;
                    line_done = 1;
                } else {
                    word_length++;
                    length++;
                }
            } while (!word_done);

            word_width = MCP_FontStringPixelLength__FPCcUi(&window->text[word_start], word_length);
            if (word_width > width) {
                int before = length - word_length;
                int count = 0;
                unsigned int total;

                line_done = 1;
                total = line_width + MCP_FontStringPixelLength__FPCcUi(&window->text[word_start], 1);
                while (total <= (unsigned short)width) {
                    count++;
                    total += MCP_FontStringPixelLength__FPCcUi(&window->text[word_start + count], 1);
                }
                length = before + count;
            } else if (newline) {
                line_done = 1;
                if (line_width + word_width > width)
                    length -= word_length;
            } else if (line_width + word_width <= width) {
                line_width = (short)(line_width + word_width);
            } else {
                length -= word_length;
                line_done = 1;
            }
        } while (!line_done);

        y += window->line_extra_height + 16;
        window->line_count++;
        if (!(window->flags & 0x20)) {
            int line_y;
            int bottom;

            saved = window->text[start + length];
            window->text[start + length] = 0;
            line_y = y + (window->vertical_offset >> 4);
            bottom = line_y + 16;
            if (bottom + window->line_extra_height > 0) {
                int top = line_y - 16;

                if (top - window->line_extra_height < 272) {
                    float pixels = MCPFONT_FontStringPixelLength__FPCc(&window->text[start]);
                    float x = (short)pixels / 2 + window->bounds.left + 15;

                    MCPFONT_FontPrintCenterScaled__FssPCcff(x, y + (window->vertical_offset >> 4), &window->text[start], 1.0f, 1.0f);
                }
            }
            window->text[start + length] = saved;
        }

        if (length > 0)
            length--;
        start += length;
        start++;
    }

    center = center < 0 ? 0 : center;
    if (!window->suppress_line_count_update && window->previous_line_count != window->line_count) {
        window->previous_line_count = window->line_count;
        window->line_count_changed = 1;
    }
    window->end_y = D_FE_00107E88 + y + (window->vertical_offset >> 4);
}
