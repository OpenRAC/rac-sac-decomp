/* func_L01_09B6A0 -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the lists of the mission menu: the mission types while the first list is
 * shown, the stages and challenges of the selected mission after that.
 */

typedef struct tMISSION {
    char pad_00[0x34];
    unsigned int typeFlags;             /* 0x34 */
} tMISSION;

typedef struct MissionTypes {
    unsigned int flags;                 /* 0x00 */
} MissionTypes;

typedef struct PauseMenuItem {
    char pad_00[0xD0];
    unsigned int value;                 /* 0xD0 */
} PauseMenuItem;

typedef struct tPAUSEMENU tPAUSEMENU;

extern int D_L01_0025EF00;
extern int D_L01_0025EF08;
extern int D_L01_0025EF0C;
extern int D_L01_0025EF10;
extern MissionTypes D_L01_00262324;
extern unsigned int D_L01_002623B0;
extern tMISSION *D_L01_003A4350[0x800];
extern tPAUSEMENU D_L01_003A6350;

extern int MISSION_GetCurrentMission__Fv(void);
extern unsigned int MISSION_GetSortedMissionListMemoryRequired__FiUib(int level, unsigned int flags,
                                                                      int all);
extern int MISSION_GetSortedMissionList__FPP8tMISSIONiUib(tMISSION **list, int level,
                                                          unsigned int flags, int all);
extern int UpdateMissionTypeList__FUi(unsigned int typeFlags);
extern PauseMenuItem *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern int UpdateStageList__FUi(unsigned int mission);
extern int UpdateChallengeList__Fv(void);

void func_L01_09B6A0(void)
{
    unsigned int i;

    if (D_L01_0025EF00 != MISSION_GetCurrentMission__Fv() || D_L01_0025EF00 == 0) {
        D_L01_0025EF00 = MISSION_GetCurrentMission__Fv();
    }
    if (D_L01_0025EF08 == 0) {
        if (MISSION_GetSortedMissionListMemoryRequired__FiUib(-1, 5, 0) < sizeof(D_L01_003A4350)) {
            D_L01_002623B0 = MISSION_GetSortedMissionList__FPP8tMISSIONiUib(D_L01_003A4350, -1, 5, 0);
        }
        D_L01_00262324.flags = 0;
        for (i = 0; i < D_L01_002623B0; i++) {
            D_L01_00262324.flags |= D_L01_003A4350[i]->typeFlags;
        }
        D_L01_0025EF0C = UpdateMissionTypeList__FUi(D_L01_00262324.flags);
    } else if (D_L01_0025EF08 == 1) {
        D_L01_0025EF10 = UpdateStageList__FUi(
            PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A6350)->value);
        UpdateChallengeList__Fv();
    }
}
