/* CLANKSTEALTH_UseStealthMultiplier__FiPC4Moby -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pays out the stealth bonus for a takedown: when the enemy is on the list of
 * unaware enemies and can be taken down silently it leaves the list and the
 * scaled experience is given, otherwise the stealth streak ends and the plain
 * amount is returned.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int isTarget : 1;      /* 0x64 */
    unsigned int stealthKind : 2;
    unsigned int otherFlags : 29;
} Moby;

extern unsigned char D_L01_0026B5E9;
extern unsigned int D_L01_0026B5E0;
extern const Moby *D_L01_0026B520[];
extern float D_L01_0026B5E4;

extern void CLANKSTEALTH_BreakStealth__Fv(void);
extern void CLANKSTEALTH_GiveXP__FUi(unsigned int amount);

/* Position of an enemy in the list, or -1. */
static __inline__ int FindEnemy(const Moby *moby)
{
    int index = -1;
    unsigned int i;

    for (i = 0; i < D_L01_0026B5E0; i++) {
        if (D_L01_0026B520[i] == moby) {
            index = i;
            break;
        }
    }
    return index;
}

int CLANKSTEALTH_UseStealthMultiplier__FiPC4Moby(int amount, const Moby *moby)
{
    int index;

    if (!D_L01_0026B5E9)
        return amount;
    index = FindEnemy(moby);
    if (index < 0) {
        CLANKSTEALTH_BreakStealth__Fv();
        return amount;
    }
    if (moby->stealthKind != 0) {
        D_L01_0026B5E0--;
        D_L01_0026B520[index] = D_L01_0026B520[D_L01_0026B5E0];
    }
    CLANKSTEALTH_GiveXP__FUi((int)(D_L01_0026B5E4 * (float)amount));
    return 0;
}
