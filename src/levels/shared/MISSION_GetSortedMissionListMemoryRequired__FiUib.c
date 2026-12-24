/* MISSION_GetSortedMissionListMemoryRequired__FiUib -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the bytes needed to list the missions of a level (-1 for all levels) whose type
 * is in the mask, without the completed ones on request. In replay mode it first sets a
 * global to 2 when a flag is set.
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
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern int D_L01_0024D68C;

int MISSION_GetSortedMissionListMemoryRequired__FiUib(int level, unsigned int types, int activeOnly)
{
    int size = 0;
    unsigned int i;
    unsigned int j;

    if (GLOBALVARS_IsInReplayMode__Fv() && GLOBAL_GetFlag__FUiUc(0x47, 1)) {
        D_L01_0024D68C = 2;
    }
    for (i = 1; i < 33; i++) {
        if (i == level || level == -1) {
            for (j = 0; j < g_MISSION_LEVEL_LIST[i].count; j++) {
                if ((g_MISSION_LEVEL_LIST[i].missions[j].state != 3 || !activeOnly) && ((g_MISSION_LEVEL_LIST[i].missions[j].type & types) || types == 5)
                    && (level == -1 || g_MISSION_LEVEL_LIST[i].missions[j].level == level)) {
                    size += sizeof(tMISSION *);
                }
            }
        }
    }
    return size;
}
