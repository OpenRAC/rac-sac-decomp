/* RENDEREFFECT_UpdateReplayEffect__Fv -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the replay text with a vignette and a tint that fade out over six seconds, and
 * advances the timer while no pause screen is open.
 */

typedef struct ApeTime {
    int frame;                  /* 0x00 */
    float deltaTime;            /* 0x04 */
} ApeTime;

extern float D_L01_00255080;

extern void RENDEREFFECT_ReplayText__Fv(void);
extern void RENDEREFFECT_Vignette__FUc(unsigned char strength);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern void RENDEREFFECT_Color__FUi(unsigned int color);
extern int PAUSEMODE_GetCurrentPauseScreen__Fv(void);
extern ApeTime *Inst__3Ape(void);

void RENDEREFFECT_UpdateReplayEffect__Fv(void)
{
    float strength;
    unsigned int color;

    RENDEREFFECT_ReplayText__Fv();
    strength = 1.0f - D_L01_00255080 / 6.0f;
    RENDEREFFECT_Vignette__FUc((int)(strength * 220.0f));
    color = COLOR_Lerp__FUiUif(0xFFFFFFFF, 0xFF2F8FCF, strength);
    RENDEREFFECT_Color__FUi((color & 0xFFFFFF) | ((int)(strength * 255.0f) << 24));
    if (PAUSEMODE_GetCurrentPauseScreen__Fv() == 0) {
        D_L01_00255080 += Inst__3Ape()->deltaTime;
    }
}
