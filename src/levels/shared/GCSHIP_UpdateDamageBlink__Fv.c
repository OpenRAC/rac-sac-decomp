/* GCSHIP_UpdateDamageBlink__Fv -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the damaged ship pulse red while the blink fades out, then restores
 * its normal colour.
 */

typedef struct Moby {
    char pad_00[0x64];
    int flags;          /* 0x64 */
    unsigned int color; /* 0x68 */
} Moby;

typedef struct GCSHIP {
    Moby *moby;       /* 0x000 */
    char pad_004[0x148];
    float blink;      /* 0x14C */
    float blinkFade;  /* 0x150 */
    int unk_154;
    float blinkPhase; /* 0x158 */
} GCSHIP;

extern GCSHIP g_gcship;
extern float cosf(float x);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159265f) {
        angle -= 6.28318531f;
    } else if (angle < -3.14159265f) {
        angle += 6.28318531f;
    }
    return angle;
}

void GCSHIP_UpdateDamageBlink__Fv(void)
{
    Moby *moby = g_gcship.moby;
    float blink = g_gcship.blink;

    if (blink > 0.0f) {
        float phase = g_gcship.blinkPhase;
        float strength = blink * blink;

        moby->color = COLOR_Lerp__FUiUif(0xFFFFFFFF, 0xFF0000FF, strength * (cosf(phase) * 0.5f + 0.5f));
        moby->flags |= 0x40;
        g_gcship.blink = blink - g_gcship.blinkFade;
        g_gcship.blinkPhase = WrapAngle(phase);
    } else {
        moby->color = 0xFFFFFFFF;
        moby->flags &= ~0x40;
    }
}
