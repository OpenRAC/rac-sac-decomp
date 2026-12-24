/* MISSION_GetSortedMissionList__FPP8tMISSIONiUib -- 616 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lists the active and completed missions of a level (-1 for all levels) whose type is in
 * the mask, without the completed ones on request, active ones first and sorted by order.
 * Returns how many there are. The index into the list and the count always hold the same
 * value; both are kept.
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

static __inline__ unsigned int CountActive(tMISSION **list, unsigned int count)
{
    unsigned int active = 0;
    unsigned int i;

    for (i = 0; i < count; i++) {
        if (list[i]->state == 2) {
            active++;
        }
    }
    return active;
}

static __inline__ void SortByOrder(tMISSION **list, unsigned int count)
{
    unsigned int i;
    unsigned int j;

    for (i = 0; i + 1 < count; i++) {
        for (j = i + 1; j < count; j++) {
            if (list[j]->order < list[i]->order) {
                tMISSION *mission = list[i];

                list[i] = list[j];
                list[j] = mission;
            }
        }
    }
}

unsigned int MISSION_GetSortedMissionList__FPP8tMISSIONiUib(tMISSION **list, int level, unsigned int types, int activeOnly)
{
    unsigned int index = 0;
    unsigned int count = 0;
    unsigned int i;

    for (i = 1; i < 33; i++) {
        if (i == level || level == -1) {
            unsigned int j;

            for (j = 0; j < g_MISSION_LEVEL_LIST[i].count; j++) {
                if (((g_MISSION_LEVEL_LIST[i].missions[j].type & types) || types == 5) && (g_MISSION_LEVEL_LIST[i].missions[j].state != 3 || !activeOnly)
                    && (g_MISSION_LEVEL_LIST[i].missions[j].state == 2 || g_MISSION_LEVEL_LIST[i].missions[j].state == 3)
                    && (level == -1 || g_MISSION_LEVEL_LIST[i].missions[j].level == level)) {
                    list[index++] = &g_MISSION_LEVEL_LIST[i].missions[j];
                    count++;
                }
            }
        }
    }
    if (count != 0) {
        int sorted = 0;

        while (!sorted) {
            unsigned int j;

            sorted = 1;
            for (j = 0; j + 1 < count; j++) {
                if (list[j]->state == 3 && list[j + 1]->state == 2) {
                    tMISSION *mission = list[j];

                    list[j] = list[j + 1];
                    list[j + 1] = mission;
                    sorted = 0;
                }
            }
        }
    }
    SortByOrder(list, CountActive(list, count));
    return count;
}
