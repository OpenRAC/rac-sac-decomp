/* MISSION_GetCurrentMission__Fv -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the active story mission, or the last completed mission when none is active.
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

tMISSION *MISSION_GetCurrentMission__Fv(void)
{
    tMISSION *last = 0;
    unsigned int level;
    unsigned int i;

    for (level = 1; level < 33; level++) {
        for (i = 0; i < g_MISSION_LEVEL_LIST[level].count; i++) {
            if (g_MISSION_LEVEL_LIST[level].missions[i].state == 3) {
                last = &g_MISSION_LEVEL_LIST[level].missions[i];
            }
            if (g_MISSION_LEVEL_LIST[level].missions[i].type == 1 && g_MISSION_LEVEL_LIST[level].missions[i].state == 2) {
                return &g_MISSION_LEVEL_LIST[level].missions[i];
            }
        }
    }
    return last;
}
