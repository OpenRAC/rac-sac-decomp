/* HUDGENHEALTHBAR_Update__FUi -- 164 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts down the display time of a health bar and fades it in or out.
 */

typedef struct HealthBar {
    int timer;                      /* 0x00: frames left before fading out */
    int alpha;                      /* 0x04 */
    unsigned int color0;            /* 0x08 */
    unsigned int color1;            /* 0x0C */
    unsigned char marker;           /* 0x10 */
    float fraction;                 /* 0x14 */
    int x;                          /* 0x18 */
    int y;                          /* 0x1C */
} HealthBar;

extern HealthBar HUDGENHEALTHBAR_g_Data[];

static __inline__ void Clamp(int *value, int lo, int hi)
{
    if (*value > hi)
        *value = hi;
    if (*value < lo)
        *value = lo;
}

void HUDGENHEALTHBAR_Update__FUi(unsigned int index)
{
    if ((HUDGENHEALTHBAR_g_Data[index].timer != 0 && --HUDGENHEALTHBAR_g_Data[index].timer != 0)
        || HUDGENHEALTHBAR_g_Data[index].alpha != 0) {
        HUDGENHEALTHBAR_g_Data[index].alpha = HUDGENHEALTHBAR_g_Data[index].timer == 0
            ? HUDGENHEALTHBAR_g_Data[index].alpha - 6 : HUDGENHEALTHBAR_g_Data[index].alpha + 6;
        Clamp(&HUDGENHEALTHBAR_g_Data[index].alpha, 0, 255);
    }
}
