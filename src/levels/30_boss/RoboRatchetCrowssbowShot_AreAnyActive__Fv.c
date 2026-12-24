/* RoboRatchetCrowssbowShot_AreAnyActive__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether any crossbow shot is currently alive.
 */

typedef struct MobyType {
    char pad_00[0x4C];
    unsigned short numActive; /* 0x4C */
} MobyType;

extern MobyType *D_L30_0025DF64;

int RoboRatchetCrowssbowShot_AreAnyActive__Fv(void)
{
    if (D_L30_0025DF64 != 0) {
        return D_L30_0025DF64->numActive != 0;
    }
    return 0;
}
