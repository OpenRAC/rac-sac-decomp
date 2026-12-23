/* GLOBALVARS_AddClankExperience__Fi -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds experience to Clank unless he already is at the highest level that
 * the current playthrough allows.
 */

typedef struct LevelProgression {
    int level;                      /* 0x0 */
    int experience;                 /* 0x4 */
    int unk_08;                     /* 0x8 */
} LevelProgression;

typedef struct GlobalVars {
    char pad_00[0x19930];
    int clankExperience;            /* 0x19930 */
} GlobalVars;

extern GlobalVars *pGV;
extern int D_L01_00293E68[];
extern LevelProgression g_LevelProgressionExperienceData_Clank[];
extern int GLOBALVARS_GetReplayCount__Fv(void);

static __inline__ LevelProgression *FindLevel(LevelProgression *table, unsigned int last)
{
    unsigned int i;

    for (i = 0; i < last; i++) {
        if (pGV->clankExperience < table[i + 1].experience)
            break;
    }
    return &table[i];
}

int GLOBALVARS_AddClankExperience__Fi(int amount)
{
    int replays = GLOBALVARS_GetReplayCount__Fv();
    int last = D_L01_00293E68[replays < 2 ? replays : 1] - 1;
    LevelProgression *current = FindLevel(g_LevelProgressionExperienceData_Clank, last);

    if (current != 0 && current->level < last)
        pGV->clankExperience += amount;
    return 1;
}
