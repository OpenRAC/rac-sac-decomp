/* CLANKSTEALTH_GiveStealthCompletion__FP4Mobyf -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rewards a stealth takedown once per enemy: the enemy enters the ring of the
 * last 24 rewarded ones, the multiplier is shown and experience is given.
 */

#define MAX_REWARDED 24

typedef struct Moby Moby;

extern unsigned char D_L01_0026B5E9; /* stealth experience can be gained */
extern unsigned int D_L01_0026B5EC;  /* number of rewarded mobies */
extern unsigned int D_L01_0026B5F0;  /* next entry to write */
extern Moby *D_L01_003B1880[MAX_REWARDED];
extern unsigned int D_L01_002AB550[]; /* experience for each level */
extern int G_levelId;

extern int CLANKSTEALTH_TextIdForMultipler__Fv(void);
extern void CLANKSTEALTH_DisplayText__FP4Mobyi(Moby *moby, int textId);
extern void CLANKSTEALTH_GiveXP__FUi(unsigned int xp);

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void ClampCount(unsigned int *count, unsigned int max)
{
    *count = *Min(count, &max);
}

void CLANKSTEALTH_GiveStealthCompletion__FP4Mobyf(Moby *moby, float amount)
{
    unsigned int i;

    if (!D_L01_0026B5E9) {
        return;
    }
    for (i = 0; i < D_L01_0026B5EC; i++) {
        if (D_L01_003B1880[i] == moby) {
            return;
        }
    }
    D_L01_003B1880[D_L01_0026B5F0] = moby;
    D_L01_0026B5EC++;
    D_L01_0026B5F0++;
    ClampCount(&D_L01_0026B5EC, MAX_REWARDED);
    D_L01_0026B5F0 %= MAX_REWARDED;
    CLANKSTEALTH_DisplayText__FP4Mobyi(moby, CLANKSTEALTH_TextIdForMultipler__Fv());
    CLANKSTEALTH_GiveXP__FUi(D_L01_002AB550[G_levelId]);
}
