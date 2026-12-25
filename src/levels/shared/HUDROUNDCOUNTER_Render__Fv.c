/* HUDROUNDCOUNTER_Render__Fv -- 536 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the round counter: its label, the current and last round in a colour
 * picked from a table by the share of rounds played, and an optional line of
 * text below. The number of rounds is tested a second time before the text is
 * formatted, although the function returned already when it is zero.
 */

typedef struct {
    float ratio;            /* 0x0 */
    float unk_04;           /* 0x4 */
    unsigned int color;     /* 0x8 */
} ColorStep;                /* 0xC */

extern unsigned int D_L01_0025CC34;
extern unsigned int D_L01_0025CC38;
extern unsigned int D_L01_0025CC3C;
extern unsigned int D_L01_0025CC40;
extern const char *D_L01_0025CC44;
extern ColorStep D_L01_002A1298[5];     /* the last ratio is 100 */
extern char D_L01_00329878[];
extern const char D_L01_0029FB68[];

extern char *GetStr__Fi(int id);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern int sprintf(char *out, const char *format, ...);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern void HUD_FontPrintLeftFixedSpacing__FssPCcfff(short x, short y, const char *text, float spacing, float scaleX, float scaleY);
extern void HUD_FontPrintLeftScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);

/* Moves an alpha value to its place in a packed colour. */
static __inline__ unsigned int AlphaBits(unsigned char alpha)
{
    return alpha << 24;
}

void HUDROUNDCOUNTER_Render__Fv(void)
{
    if (D_L01_0025CC40 != 0 && D_L01_0025CC3C != 0) {
        char *label = GetStr__Fi(D_L01_0025CC34);
        float ratio;
        float t;
        unsigned int color;
        unsigned int step;
        unsigned int i;

        HUD_FontSetColor__FUi(AlphaBits(D_L01_0025CC40) | 0xFFFFFF);
        HUD_FontPrintLeft__FssPCc(380, 58, label);

        ratio = (float)D_L01_0025CC38 / (float)D_L01_0025CC3C;
        step = 0;
        for (i = 0; i < 5; i++) {
            if (D_L01_002A1298[i].ratio < ratio) {
                step = i;
            }
        }
        t = (ratio - D_L01_002A1298[step].ratio) / (D_L01_002A1298[step + 1].ratio - D_L01_002A1298[step].ratio);
        color = COLOR_Lerp__FUiUif(D_L01_002A1298[step].color, D_L01_002A1298[step + 1].color, t);
        HUD_FontSetColor__FUi((color & 0xFFFFFF) | AlphaBits(D_L01_0025CC40));

        if (D_L01_0025CC3C != 0) {
            sprintf(D_L01_00329878, D_L01_0029FB68, D_L01_0025CC38, D_L01_0025CC3C);
        }
        HUD_FontPrintLeftFixedSpacing__FssPCcfff(380, 77, D_L01_00329878, 15.0f, 1.5f, 1.5f);
        if (D_L01_0025CC44 != 0) {
            HUD_FontPrintLeftScaled__FssPCcff(380, 92, D_L01_0025CC44, 0.8f, 0.8f);
        }
    }
}
