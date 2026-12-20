/* MOBY_GetMobyTypeSpawnedDeathCount__FPC8MobyType -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the death-count slot of the moby type by its index in the level's
 * type table and returns the count stored for the current level, or 0 when the
 * type has no slot.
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

int MOBY_GetMobyTypeSpawnedDeathCount__FPC8MobyType(const MobyType *type)
{
    unsigned char slot;

    slot = D_L01_00322188[type - G_UberBOG->mobyTypes];
    if (slot == 0xFF) {
        return 0;
    }
    return pGV->deathCounts[G_levelId][slot];
}
