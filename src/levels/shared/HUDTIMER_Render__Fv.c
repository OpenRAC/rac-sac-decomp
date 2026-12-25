/* HUDTIMER_Render__Fv -- 1080 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the countdown of the HUD: its label, then minutes, seconds and
 * hundredths. The digits blink between the two colours of the first warning
 * level whose limit the remaining time has not passed.
 */

typedef struct TimerWarning {
    float limit;                    /* 0x00 */
    float period;                   /* 0x04 */
    unsigned int colorOdd;          /* 0x08 */
    unsigned int colorEven;         /* 0x0C */
} TimerWarning;

extern unsigned int D_L01_0025CC60;
extern float D_L01_0025CC5C;
extern unsigned char D_L01_0025CCF8;
extern char HUDTIMER_G_Textbuffer[];
extern int D_L01_0025CC58;
extern float D_L01_0025CC64;
extern float D_L01_0025CC68;
extern int D_L01_0025CC6C;
extern float D_L01_0025CC70;
extern TimerWarning D_L01_002A12D8[3];
extern char D_L01_00329898[];
extern char D_L01_0029FB70[];
extern char D_L01_0029FB78[];
extern char D_L01_0029FB80[];
extern char D_L01_0029FB88[];

extern char *GetStr__Fi(int id);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintLeftScaled__FssPCcff(short x, short y, const char *text, float scaleX,
                                              float scaleY);
extern void HUD_FontPrintLeftFixedSpacing__FssPCcfff(short x, short y, const char *text,
                                                     float spacing, float scaleX, float scaleY);
extern int HUD_FontStringPixelLength__FPCc(const char *text);
extern int sprintf(char *out, const char *format, ...);
extern unsigned int strlen(const char *s);

static __inline__ unsigned int WithAlpha(unsigned int color, unsigned char alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static __inline__ float FixedWidth(const char *text, const float *spacing)
{
    return *spacing * strlen(text);
}

void HUDTIMER_Render__Fv(void)
{
    int i;
    int phase;
    int minutes;
    int seconds;
    int hundredths;
    float rest;
    float x;
    const char *label;

    if (D_L01_0025CC60 == 0)
        return;
    for (i = 0; i < 3; i++) {
        if (D_L01_0025CC5C <= D_L01_002A12D8[i].limit)
            break;
    }
    if (i < 3) {
        phase = (D_L01_0025CC5C - 1.0f) / D_L01_002A12D8[i].period;
        if (D_L01_0025CCF8)
            label = HUDTIMER_G_Textbuffer;
        else
            label = GetStr__Fi(D_L01_0025CC58);
        HUD_FontSetColor__FUi(WithAlpha(0xFFFFFF, D_L01_0025CC60));
        HUD_FontPrintLeftScaled__FssPCcff(D_L01_0025CC6C, 0x3A, label, D_L01_0025CC64,
                                          D_L01_0025CC64);
        if (phase & 1)
            HUD_FontSetColor__FUi(WithAlpha(D_L01_002A12D8[i].colorOdd, D_L01_0025CC60));
        else
            HUD_FontSetColor__FUi(WithAlpha(D_L01_002A12D8[i].colorEven, D_L01_0025CC60));

        minutes = D_L01_0025CC5C / 60.0f;
        rest = D_L01_0025CC5C - minutes * 60;
        seconds = rest;
        hundredths = (rest - seconds) * 100.0f;

        x = D_L01_0025CC6C;
        sprintf(D_L01_00329898, D_L01_0029FB70, minutes);
        HUD_FontPrintLeftFixedSpacing__FssPCcfff(x, 0x4D, D_L01_00329898, D_L01_0025CC70,
                                                 D_L01_0025CC68, D_L01_0025CC68);
        x += FixedWidth(D_L01_00329898, &D_L01_0025CC70) + -2.0f;
        HUD_FontPrintLeftScaled__FssPCcff(x, 0x4D, D_L01_0029FB78, D_L01_0025CC68, D_L01_0025CC68);
        x += HUD_FontStringPixelLength__FPCc(D_L01_0029FB78);
        sprintf(D_L01_00329898, D_L01_0029FB80, seconds);
        HUD_FontPrintLeftFixedSpacing__FssPCcfff(x, 0x4D, D_L01_00329898, D_L01_0025CC70,
                                                 D_L01_0025CC68, D_L01_0025CC68);
        x += FixedWidth(D_L01_00329898, &D_L01_0025CC70);
        HUD_FontPrintLeftScaled__FssPCcff(x, 0x49, D_L01_0029FB88, D_L01_0025CC68 * 0.65f,
                                          D_L01_0025CC68 * 0.65f);
        x += 4.0f;
        sprintf(D_L01_00329898, D_L01_0029FB80, hundredths);
        HUD_FontPrintLeftFixedSpacing__FssPCcfff(x, 0x49, D_L01_00329898, D_L01_0025CC70 * 0.65f,
                                                 D_L01_0025CC68 * 0.65f, D_L01_0025CC68 * 0.65f);
    }
}
