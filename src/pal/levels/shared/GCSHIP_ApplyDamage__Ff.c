/* GCSHIP_ApplyDamage__Ff -- 176 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Reduces the Giant Clank ship health by a damage amount, clamped at zero,
 * and shows the health HUD when the ship timer has expired.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1369E0.c.
 */

typedef struct {
    char pad00[0x2C];
    float health;          /* 0x2C */
    char pad30[0x13C - 0x30];
    float timer;           /* 0x13C */
    char pad140[0x14C - 0x140];
    float timerA;          /* 0x14C */
    float timerStep;       /* 0x150 */
    float timerB;          /* 0x154 */
    float timerC;          /* 0x158 */
} GCShip;

extern GCShip g_gcship;
extern unsigned char D_L24_00227504;
extern void HUD_ShowHealth__Fi(int);

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static __inline__ int NotPositive(float x)
{
    return x <= 0.0f;
}

void GCSHIP_ApplyDamage__Ff(float dmg)
{
    if (D_L24_00227504 == 0) {
        if (g_gcship.timerA <= 0.0f)
            g_gcship.timerC = 0.0f;
        g_gcship.timerA = 1.0f;
        g_gcship.timerStep = 5.0f * (1.0f / 25.0f);
        g_gcship.timerB = 0.0f;
        if ((unsigned char)NotPositive(g_gcship.timer)) {
            float v = g_gcship.health - dmg;
            float zero = 0.0f;

            g_gcship.health = *Max(&v, &zero);
            HUD_ShowHealth__Fi(75);
        }
    }
}
