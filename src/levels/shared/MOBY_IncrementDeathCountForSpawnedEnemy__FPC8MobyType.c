/* MOBY_IncrementDeathCountForSpawnedEnemy__FPC8MobyType -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the death-count slot of the moby type and, when it has one,
 * increments the count stored for the current level unless it is saturated.
 */

typedef struct MobyType {
    char pad_00[0x50];
} MobyType;

typedef struct UberBOG {
    char pad_00[0x34];
    MobyType *mobyTypes;            /* 0x34 */
} UberBOG;

typedef struct GlobalVars {
    char pad_00000[0x196E0];
    unsigned short deathCounts[1][8]; /* 0x196E0, one row per level */
} GlobalVars;

extern UberBOG *G_UberBOG;
extern GlobalVars *pGV;
extern int G_levelId;
extern unsigned char D_L01_00322188[];

void MOBY_IncrementDeathCountForSpawnedEnemy__FPC8MobyType(const MobyType *type)
{
    unsigned char slot;

    slot = D_L01_00322188[type - G_UberBOG->mobyTypes];
    if (slot != 0xFF) {
        if (pGV->deathCounts[G_levelId][slot] < 0xFFFE) {
            pGV->deathCounts[G_levelId][slot]++;
        }
    }
}
