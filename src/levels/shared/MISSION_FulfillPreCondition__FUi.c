/* MISSION_FulfillPreCondition__FUi -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fulfills the opening condition of every mission of a level and makes the missions active.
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
extern void MISSION_FulfillCondition__FUi19eMISSION_CONDITIONSUiUi(unsigned int level, unsigned int condition, unsigned int id, unsigned int value);

void MISSION_FulfillPreCondition__FUi(unsigned int level)
{
    unsigned int i;

    for (i = 0; i < g_MISSION_LEVEL_LIST[level].count; i++) {
        MISSION_FulfillCondition__FUi19eMISSION_CONDITIONSUiUi(g_MISSION_LEVEL_LIST[level].missions[i].level, g_MISSION_LEVEL_LIST[level].missions[i].condition,
            g_MISSION_LEVEL_LIST[level].missions[i].conditionId, g_MISSION_LEVEL_LIST[level].missions[i].conditionValue);
        g_MISSION_LEVEL_LIST[level].missions[i].state = 2;
    }
}
