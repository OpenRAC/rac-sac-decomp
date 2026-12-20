/* MISSION_LevelHasAnyOfTheseMissionTypes__FiUi -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether any mission of the given level has a type bit in the mask;
 * a mask of 5 matches any level that has at least one mission.
 */

struct MissionDef {
    unsigned char type;         /* 0x00 */
    char pad_01[0x5F];
};

struct MissionLevel {
    struct MissionDef *missions; /* 0x0 */
    unsigned int count;          /* 0x4 */
};

extern struct MissionLevel g_MISSION_LEVEL_LIST[];

int MISSION_LevelHasAnyOfTheseMissionTypes__FiUi(int level, unsigned int types)
{
    unsigned int i;

    for (i = 0; i < g_MISSION_LEVEL_LIST[level].count; i++) {
        if ((g_MISSION_LEVEL_LIST[level].missions[i].type & types) || types == 5)
            return 1;
    }
    return 0;
}
