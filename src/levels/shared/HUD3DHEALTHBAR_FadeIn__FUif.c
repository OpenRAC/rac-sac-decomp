/* HUD3DHEALTHBAR_FadeIn__FUif -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts fading a floating health bar in towards an opacity, or keeps it steady if it
 * is already that opaque; its display time starts again.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct HealthBar3D {
    VEC3 pos;                       /* 0x00 */
    float alpha;                    /* 0x0C */
    float targetAlpha;              /* 0x10 */
    int state;                      /* 0x14 */
    float value;                    /* 0x18 */
    float maximum;                  /* 0x1C */
    float timeLeft;                 /* 0x20 */
    float duration;                 /* 0x24 */
} HealthBar3D;

extern HealthBar3D D_L01_003AA710[8];

void HUD3DHEALTHBAR_FadeIn__FUif(unsigned int index, float alpha)
{
    if (alpha > D_L01_003AA710[index].alpha) {
        D_L01_003AA710[index].targetAlpha = alpha;
        D_L01_003AA710[index].state = 2;
        D_L01_003AA710[index].timeLeft = D_L01_003AA710[index].duration;
    } else {
        D_L01_003AA710[index].timeLeft = D_L01_003AA710[index].duration;
        D_L01_003AA710[index].state = 3;
    }
}
