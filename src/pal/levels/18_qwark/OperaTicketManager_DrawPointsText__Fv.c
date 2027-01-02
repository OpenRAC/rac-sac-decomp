/* OperaTicketManager_DrawPointsText__Fv -- 732 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the points just won or lost in the opera: every active value rises, fades out
 * after a second, and is counted into the total step by step; what is left is added when
 * the value goes away. The retail code also gives the last addition its limits in the
 * wrong order: it only keeps the total from going under zero.
 */

typedef struct PointsText {
    int points;                     /* 0x00 */
    int y;                          /* 0x04 */
    float time;                     /* 0x08 */
    int step;                       /* 0x0C */
    int remaining;                  /* 0x10 */
    unsigned char active;           /* 0x14 */
} PointsText;

extern PointsText D_L18_0034D588[16];

/* points of the player */
extern int D_L18_002144F8;

/* "%+i" */
extern const char D_L18_0024B3F8[];

extern void OperaTicketManager_UpdateQueuedText__Fv(void);

extern void HUD_FontSetColor__FUi(unsigned int color);
extern int sprintf(char *out, const char *format, ...);
extern void HUD_FontPrintRight__FssPCc(short x, short y, const char *text);

static __inline__ const int *Clamp(const int *value, const int *low, const int *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

static __inline__ float Sign(float value)
{
    return value < 0.0f ? -1.0f : 1.0f;
}

static __inline__ unsigned int FadeAlpha(unsigned int color, float amount)
{
    int alpha = color >> 24;

    return (color & 0xFFFFFF) | (((int)(-alpha * amount) + alpha) << 24);
}

static __inline__ unsigned int FadeOut(unsigned int color, float t)
{
    if (t > 1.0f) {
        t -= 1.0f;
        return FadeAlpha(color, t * 2.0f);
    }
    return color;
}

void OperaTicketManager_DrawPointsText__Fv(void)
{
    unsigned int i;

    OperaTicketManager_UpdateQueuedText__Fv();
    for (i = 0; i < 16; i++) {
        PointsText *text = &D_L18_0034D588[i];

        if (text->active) {
            char string[128];
            unsigned int color;

            text->time += 1.0f / 25.0f;
            text->y--;
            if (text->time > 1.5f)
                text->time = 1.5f;
            color = text->points > 0 ? 0xFFFF9999 : 0xFF3333FF;
            color = FadeOut(color, text->time);
            if (text->time > 1.2f) {
                int step = text->step;

                text->remaining -= step;
                if (text->remaining < 0) {
                    step += text->remaining;
                    text->remaining = 0;
                }
                D_L18_002144F8 += (int)(step * Sign(text->points));
                {
                    int low = 0;
                    int high = 999999;

                    D_L18_002144F8 = *Clamp(&D_L18_002144F8, &low, &high);
                }
            }
            HUD_FontSetColor__FUi(color);
            sprintf(string, D_L18_0024B3F8, text->points);
            HUD_FontPrintRight__FssPCc(475, text->y, string);
            HUD_FontSetColor__FUi(0xFFFFFFFF);
            if (text->time >= 1.5f) {
                if (text->remaining != 0) {
                    D_L18_002144F8 += (int)(text->remaining * Sign(text->points));
                    {
                        int low = 0;
                        int high = 999999;

                        D_L18_002144F8 = *Clamp(&low, &D_L18_002144F8, &high);
                    }
                }
                text->active = 0;
            }
        }
    }
}
