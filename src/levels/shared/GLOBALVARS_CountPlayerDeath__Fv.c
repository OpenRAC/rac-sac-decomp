/* GLOBALVARS_CountPlayerDeath__Fv -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Depending on the game type of the current level, one of the byte death
 * counters of pGV is increased by one, unless it has already reached 12.
 * The cases are laid out in the retail order 0, 1, 3, 2.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GLOBALVARS_ReducePlayerDeaths__Fv.c.
 */

typedef struct GlobalVars {
    char pad[0xEE4];
    unsigned char deaths[4];
} GlobalVars;

extern GlobalVars *pGV;
extern unsigned int G_levelId;

extern int LEVEL_GetGameType__FUi(unsigned int levelId);

void GLOBALVARS_CountPlayerDeath__Fv(void)
{
    int mode = LEVEL_GetGameType__FUi(G_levelId);

    switch (mode) {
    case 0: {
        unsigned char c = pGV->deaths[1];
        if (c < 12)
            pGV->deaths[1] = c + 1;
        break;
    }
    case 1: {
        unsigned char c = pGV->deaths[0];
        if (c < 12)
            pGV->deaths[0] = c + 1;
        break;
    }
    case 3: {
        unsigned char c = pGV->deaths[2];
        if (c < 12)
            pGV->deaths[2] = c + 1;
        break;
    }
    case 2: {
        unsigned char c = pGV->deaths[3];
        if (c < 12)
            pGV->deaths[3] = c + 1;
        break;
    }
    }
}
