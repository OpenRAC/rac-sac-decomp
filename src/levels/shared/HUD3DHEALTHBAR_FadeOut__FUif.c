/* HUD3DHEALTHBAR_FadeOut__FUif -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts fading a floating health bar out towards an opacity, or leaves it steady if
 * it is already that faint.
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

void HUD3DHEALTHBAR_FadeOut__FUif(unsigned int index, float alpha)
{
    if (alpha < D_L01_003AA710[index].alpha) {
        D_L01_003AA710[index].targetAlpha = alpha;
        D_L01_003AA710[index].state = 1;
    } else {
        D_L01_003AA710[index].state = 3;
    }
}
