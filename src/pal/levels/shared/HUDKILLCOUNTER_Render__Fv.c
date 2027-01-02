/* HUDKILLCOUNTER_Render__Fv -- 716 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the kill counter of the heads-up display: its label, then the kills made and the kills to make. The
 * colour of the numbers follows the progress through a table, with a flash each time the frame counter is a
 * multiple of the period of the row; after a new kill they also grow and turn red for twenty-five frames.
 */

typedef struct KillColor {
    float fraction;                 /* 0x00 progress from which the row applies */
    unsigned int period;            /* 0x04 frames between two flashes */
    unsigned int color;             /* 0x08 */
} KillColor;

/* How opaque the counter is; the whole word is tested to know whether it shows. */
typedef union CounterAlpha {
    int visible;
    unsigned char alpha;
} CounterAlpha;

/* Frame counter. */
extern unsigned int D_L01_0025CC14;

/* Text of the label. */
extern int D_L01_0025CC18;

/* Kills made. */
extern unsigned int D_L01_0025CC1C;

/* Kills to make. */
extern unsigned int D_L01_0025CC20;

extern CounterAlpha D_L01_0025CC24;

/* Frames left of the effect of a new kill. */
extern unsigned int D_L01_0025CC28;

/* Kills shown in the last frame. */
extern unsigned int D_L01_0025CC2C;

extern KillColor D_L01_002A1258[];
extern const char D_L01_0029FB58[];
extern char D_L01_00329868[];
extern char *GetStr__Fi(int id);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);

extern void HUD_FontPrintLeftFixedSpacing__FssPCcfff(short x, short y, const char *text, float spacing, float scaleX,
                                                     float scaleY);

extern unsigned int COLOR_Lerp__FUiUif(unsigned int a, unsigned int b, float t);
extern int sprintf(char *out, const char *format, ...);

void HUDKILLCOUNTER_Render__Fv(void)
{
    if (D_L01_0025CC24.visible != 0) {
        const char *label = GetStr__Fi(D_L01_0025CC18);
        float fraction;
        float t;
        float scale;
        unsigned int index;
        unsigned int next;
        unsigned int color;
        unsigned int i;

        HUD_FontSetColor__FUi((D_L01_0025CC24.alpha << 24) | 0xFFFFFF);
        HUD_FontPrintLeft__FssPCc(35, 100, label);
        fraction = (float)D_L01_0025CC1C / (float)D_L01_0025CC20;
        index = 0;
        for (i = 0; i < 5; i++) {
            if (D_L01_002A1258[i].fraction < fraction) {
                index = i;
            }
        }
        next = index + 1;
        t = 1.0f;
        if (D_L01_0025CC14 % D_L01_002A1258[index].period != 0) {
            t = (fraction - D_L01_002A1258[index].fraction) / (D_L01_002A1258[next].fraction - D_L01_002A1258[index].fraction);
        }
        color = COLOR_Lerp__FUiUif(D_L01_002A1258[index].color, D_L01_002A1258[next].color, t);

        scale = (float)D_L01_0025CC28 / 25.0f + 1.0f;
        if (D_L01_0025CC28 != 0) {
            color = COLOR_Lerp__FUiUif(color, 0xFF0000FF, scale - 1.0f);
            D_L01_0025CC28--;
        }
        if (D_L01_0025CC2C != D_L01_0025CC1C) {
            D_L01_0025CC28 = 25;
        }
        D_L01_0025CC2C = D_L01_0025CC1C;
        HUD_FontSetColor__FUi((color & 0xFFFFFF) | (D_L01_0025CC24.alpha << 24));
        sprintf(D_L01_00329868, D_L01_0029FB58, D_L01_0025CC1C, D_L01_0025CC20);
        HUD_FontPrintLeftFixedSpacing__FssPCcfff(35, 119, D_L01_00329868, 13.0f, 1.1f, scale * 1.1f);
    }
}
