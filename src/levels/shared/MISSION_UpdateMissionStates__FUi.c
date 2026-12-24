/* MISSION_UpdateMissionStates__FUi -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens and completes the missions of a level whose conditions are met, one story mission
 * at a time. Tells whether every story mission of the level is completed.
 */

typedef struct tMISSION {
    unsigned char type;         /* 0x00 */
    char pad_01[0xB];
    int state;                  /* 0x0C */
    int order;                  /* 0x10 */
    unsigned int condition;     /* 0x14 */
    unsigned int conditionId;   /* 0x18 */
    unsigned int conditionValue; /* 0x1C */
    char pad_20[0x10];
    int level;                  /* 0x30 */
    char pad_34[0x2C];
} tMISSION;

struct MissionLevel {
    tMISSION *missions;         /* 0x0 */
    unsigned int count;         /* 0x4 */
};

extern struct MissionLevel g_MISSION_LEVEL_LIST[];
extern int D_L01_0024EBA8;
extern int func_L01_028A10(unsigned int level, tMISSION *mission);
extern int func_L01_028A38(unsigned int level, tMISSION *mission);

static __inline__ void SetState(tMISSION *mission, int state)
{
    mission->state = state;
}

static __inline__ int GetType(const tMISSION *mission)
{
    return mission->type;
}

int MISSION_UpdateMissionStates__FUi(unsigned int level)
{
    unsigned int i;
    int total = 0;
    int completed = 0;

    for (i = 0; i < g_MISSION_LEVEL_LIST[level].count; i++) {
        if (g_MISSION_LEVEL_LIST[level].missions[i].state == 1
            && func_L01_028A10(level, &g_MISSION_LEVEL_LIST[level].missions[i])) {
            if (GetType(&g_MISSION_LEVEL_LIST[level].missions[i]) == 1) {
                if (D_L01_0024EBA8 == 0) {
                    SetState(&g_MISSION_LEVEL_LIST[level].missions[i], 2);
                    D_L01_0024EBA8 = 1;
                }
            } else {
                SetState(&g_MISSION_LEVEL_LIST[level].missions[i], 2);
            }
        }
        if (g_MISSION_LEVEL_LIST[level].missions[i].state == 2
            && func_L01_028A38(level, &g_MISSION_LEVEL_LIST[level].missions[i])) {
            SetState(&g_MISSION_LEVEL_LIST[level].missions[i], 3);
            if (GetType(&g_MISSION_LEVEL_LIST[level].missions[i]) == 1) {
                D_L01_0024EBA8 = 0;
            }
        }
        if (GetType(&g_MISSION_LEVEL_LIST[level].missions[i]) & 1) {
            total++;
            if (g_MISSION_LEVEL_LIST[level].missions[i].state == 3) {
                completed++;
            }
        }
    }
    return total == completed;
}
