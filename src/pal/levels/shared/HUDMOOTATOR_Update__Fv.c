/* HUDMOOTATOR_Update__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts the mootator notice down while it is showing, fading it in and, on its
 * last frame, back out, with the opacity limited to 255.
 */

typedef struct HUDMOOTATOR_Data {
    int framesLeft;                 /* 0x00 */
    unsigned int opacity;           /* 0x04 */
    int unk_08;                     /* 0x08 */
    unsigned int unk_0C;            /* 0x0C */
    unsigned int unk_10;            /* 0x10 */
    unsigned char unk_14;           /* 0x14 */
    int captionId;                  /* 0x18 */
} HUDMOOTATOR_Data;

extern HUDMOOTATOR_Data HUDMOOTATOR_g_Data;

extern int HUDMOOTATOR_IsShowing__Fv(void);

static __inline__ void LimitTo(unsigned int *value, unsigned int max)
{
    if (max < *value)
        *value = max;
}

void HUDMOOTATOR_Update__Fv(void)
{
    if (HUDMOOTATOR_IsShowing__Fv()) {
        HUDMOOTATOR_g_Data.framesLeft--;
        HUDMOOTATOR_g_Data.opacity = HUDMOOTATOR_g_Data.framesLeft == 0 ? HUDMOOTATOR_g_Data.opacity - 6 : HUDMOOTATOR_g_Data.opacity + 6;
        LimitTo(&HUDMOOTATOR_g_Data.opacity, 255);
    }
}
