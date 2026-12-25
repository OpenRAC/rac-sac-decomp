/* LEVEL_InitDifficulty__Fv -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the difficulty of the level from the tuning value of its game type.
 * The first time a type 0 level starts, its tuning value is set to a quarter of
 * the type 1 value.
 */

typedef struct GlobalVars {
    char pad_0000[0xEE4];
    unsigned char tuning_EE4;       /* 0xEE4 */
    unsigned char tuning_EE5;       /* 0xEE5 */
    unsigned char tuning_EE6;       /* 0xEE6 */
    unsigned char tuning_EE7;       /* 0xEE7 */
    unsigned char tuningReady;      /* 0xEE8 */
} GlobalVars;

extern int G_levelId;
extern GlobalVars *pGV;
extern unsigned int D_L01_0031AAD4;

extern unsigned int LEVEL_GetGameType__FUi(unsigned int levelId);

void LEVEL_InitDifficulty__Fv(void)
{
    int type = LEVEL_GetGameType__FUi(G_levelId);
    unsigned int tuning;

    if (pGV->tuningReady == 0 && type == 0) {
        pGV->tuning_EE5 = pGV->tuning_EE4 * 0.25f;
        pGV->tuningReady = 1;
    }
    switch (type) {
    case 0:
        tuning = pGV->tuning_EE5;
        break;
    case 1:
        tuning = pGV->tuning_EE4;
        break;
    case 3:
        tuning = pGV->tuning_EE6;
        break;
    case 2:
        tuning = pGV->tuning_EE7;
        break;
    default:
        tuning = 0;
        break;
    }
    D_L01_0031AAD4 = tuning >> 2;
}
