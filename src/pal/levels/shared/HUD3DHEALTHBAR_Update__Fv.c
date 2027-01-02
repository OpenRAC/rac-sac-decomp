/* HUD3DHEALTHBAR_Update__Fv -- 400 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances the health bars that float over objects: a bar fades out or in until it has
 * its target opacity, then waits, and starts to fade out when its time has run out.
 */

typedef struct HealthBar {
    float pos[3];               /* 0x00 */
    float alpha;                /* 0x0C */
    float alphaTarget;          /* 0x10 */
    int state;                  /* 0x14 */
    float health;               /* 0x18 */
    float maxHealth;            /* 0x1C */
    float timeLeft;             /* 0x20 */
    float duration;             /* 0x24 */
} HealthBar;

extern HealthBar D_L01_003AA710[8];
extern void HUD3DHEALTHBAR_FadeOut__FUif(unsigned int index, float alpha);

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *b < *a ? b : a;
}

void HUD3DHEALTHBAR_Update__Fv(void)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        if (D_L01_003AA710[i].state == 1) {
            D_L01_003AA710[i].alpha -= 1.5f * (1.0f / 25.0f);
            D_L01_003AA710[i].alpha = *Max(&D_L01_003AA710[i].alpha, &D_L01_003AA710[i].alphaTarget);
            if (D_L01_003AA710[i].alpha == D_L01_003AA710[i].alphaTarget)
                D_L01_003AA710[i].state = 3;
        } else if (D_L01_003AA710[i].state == 2) {
            D_L01_003AA710[i].alpha += 1.5f * (1.0f / 25.0f);
            D_L01_003AA710[i].alpha = *Min(&D_L01_003AA710[i].alpha, &D_L01_003AA710[i].alphaTarget);
            if (D_L01_003AA710[i].alpha == D_L01_003AA710[i].alphaTarget) {
                D_L01_003AA710[i].state = 3;
                D_L01_003AA710[i].timeLeft = D_L01_003AA710[i].duration;
            }
        } else if (D_L01_003AA710[i].state == 3) {
            D_L01_003AA710[i].timeLeft -= 1.0f / 25.0f;
            if (D_L01_003AA710[i].timeLeft <= 0.0f)
                HUD3DHEALTHBAR_FadeOut__FUif(i, 0.0f);
        }
    }
}
