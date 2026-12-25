/* IsSameLevel__FP8tMISSIONP15tPAUSEMENU_NODE -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a mission belongs to the current level, leaving out the missions and menu
 * entries that the progress flags of the game hide.
 */

typedef struct tMISSION {
    char pad_00[0x30];
    int level;                                  /* 0x30 */
    int kind;                                   /* 0x34 */
} tMISSION;

typedef struct tPAUSEMENU_NODE {
    char pad_00[0xD0];
    int action;                                 /* 0xD0 */
} tPAUSEMENU_NODE;

extern int G_levelId;
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);

int IsSameLevel__FP8tMISSIONP15tPAUSEMENU_NODE(tMISSION *mission, tPAUSEMENU_NODE *node)
{
    if (mission->level == G_levelId) {
        if (node->action == 0x15E2 && !GLOBAL_GetFlag__FUiUc(0xA9, 0xFF))
            return 0;
        if (node->action == 0x15E4 && GLOBAL_GetFlag__FUiUc(0xA9, 0xFF) == 1)
            return 0;
        if (mission->kind == 2 && GLOBAL_GetFlag__FUiUc(0xC8, 0xFF) == 1)
            return 0;
        if (mission->kind == 8 && !GLOBAL_GetFlag__FUiUc(0xC8, 0xFF))
            return 0;
        return 1;
    }
    return 0;
}
