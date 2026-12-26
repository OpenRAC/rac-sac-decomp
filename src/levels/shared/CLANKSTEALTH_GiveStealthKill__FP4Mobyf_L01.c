/* CLANKSTEALTH_GiveStealthKill__FP4Mobyf -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rewards a stealth kill: raises the multiplier up to its limit, shows the
 * matching text at the enemy and records the enemy in the list of kills.
 */

struct Moby;

extern unsigned char D_L01_0026B5E9;
extern unsigned int D_L01_0026B5E0;
extern struct Moby *D_L01_0026B520[0x30];
extern float D_L01_0026B5E4;
extern unsigned char D_L01_0026B5E8;
extern int CLANKSTEALTH_TextIdForMultipler__Fv(void);
extern void CLANKSTEALTH_DisplayText__FP4Mobyi(struct Moby *moby, int textId);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float MinValue(float a, float b)
{
    return *Min(&a, &b);
}

/* Remembers an enemy that was taken out unseen. */
static __inline__ void AddKill(struct Moby *moby)
{
    unsigned int count = D_L01_0026B5E0;

    if (count < 0x30) {
        D_L01_0026B5E0 = count + 1;
        D_L01_0026B520[count] = moby;
    }
}

void CLANKSTEALTH_GiveStealthKill__FP4Mobyf(struct Moby *moby, float amount)
{
    if (D_L01_0026B5E9) {
        D_L01_0026B5E8 = 0;
        D_L01_0026B5E4 = MinValue(D_L01_0026B5E4 + 0.03f, 1.3f);
        CLANKSTEALTH_DisplayText__FP4Mobyi(moby, CLANKSTEALTH_TextIdForMultipler__Fv());
        AddKill(moby);
    }
}
