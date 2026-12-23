/* MISSION_GetCurrentMission__Fi -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the active mission of a level: the kind 2 entry with the highest priority,
 * else a kind 1 entry, else a kind 3 entry.
 */
struct MissionDef {
    unsigned char state;    /* 0x00 */
    char pad1[11];
    int type;               /* 0x0C */
    int priority;           /* 0x10 */
    char pad2[0x4C];        /* stride 0x60 */
};

struct MissionLevel {
    struct MissionDef *missions; /* 0x00 */
    unsigned int count;          /* 0x04 */
};

extern struct MissionLevel g_MISSION_LEVEL_LIST[];

struct MissionDef *MISSION_GetCurrentMission__Fi(int level)
{
    struct MissionDef *best = 0;
    struct MissionDef *third = 0;
    struct MissionDef *second = 0;
    unsigned int i;

    for (i = 0; i < g_MISSION_LEVEL_LIST[level].count; i++) {
        if (g_MISSION_LEVEL_LIST[level].missions[i].state == 1) {
            if (g_MISSION_LEVEL_LIST[level].missions[i].type == 2) {
                if (best == 0 || g_MISSION_LEVEL_LIST[level].missions[i].priority > best->priority) {
                    best = &g_MISSION_LEVEL_LIST[level].missions[i];
                }
            } else if (g_MISSION_LEVEL_LIST[level].missions[i].type == 3) {
                third = &g_MISSION_LEVEL_LIST[level].missions[i];
            } else if (g_MISSION_LEVEL_LIST[level].missions[i].type == 1) {
                second = &g_MISSION_LEVEL_LIST[level].missions[i];
            }
        }
    }
    if (best) {
        return best;
    }
    return second ? second : third;
}
