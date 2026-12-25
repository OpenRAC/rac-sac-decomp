/* TimedButtonController_HandleInput__FP4Mobyf -- 824 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the input of the rhythm game for one frame: records the pressed buttons
 * with their beat, grades the section once it is over, follows a held note and
 * then judges the current note. A zero offset is taken from the beat.
 */

typedef struct TimedButtonControllerSectionInfo {
    char pad_00[0x14];
    int firstBeat;                          /* 0x14 */
} TimedButtonControllerSectionInfo;

typedef struct TimedButtonData {
    TimedButtonControllerSectionInfo *section; /* 0x00 */
    int unk_04;                             /* 0x04 */
    int unk_08;                             /* 0x08 */
    int result;                             /* 0x0C */
} TimedButtonData;

typedef struct Moby {
    char pad_00[0x58];
    TimedButtonData *data;                  /* 0x58 */
} Moby;

typedef struct ButtonIcon {
    unsigned int texture;                   /* 0x00 */
    int row;                                /* 0x04 */
    unsigned int mask;                      /* 0x08 */
    int unk_0C;                             /* 0x0C */
} ButtonIcon;

extern ButtonIcon D_L02_0024A768[];
extern ButtonIcon D_L02_0024A778[];
extern float D_L02_00348F58[240];
extern unsigned char D_L02_00349318[];
extern unsigned char D_L02_00348E68[];
extern int D_L02_0034940C;
extern int D_L02_00349428;
extern int D_L02_00348E5C;
extern int D_L02_00348E58;
extern int D_L02_00348E60;
extern int D_L02_00348E48;
extern int D_L02_00348E4C;
extern int D_L02_00348E50;
extern int D_L02_0021237C;
extern int D_L02_00212388;
extern int D_L02_0021238C;
extern unsigned char g_tbcDisplayHelpMessage;
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern unsigned int CONTROLLER_GetButtonsDown__FUi(unsigned int pad);
extern float TimedButtonController_GetBeatsLeftForInput__FP4Moby(Moby *moby);
extern unsigned char GLOBALVARS_IncrementTimingAces__Fv(void);
extern unsigned char GLOBALVARS_IncrementTimingLosses__Fv(void);
extern void GLOBALVARS_SetTimingAces__FUc(unsigned char value);
extern void GLOBALVARS_SetTimingLosses__FUc(unsigned char value);
extern void GLOBALVARS_IncrementGlobalTimingDifficulty__Fv(void);
extern void GLOBALVARS_DecrementGlobalTimingDifficulty__Fv(void);
extern void TimedButtonController_ProcessCurrentInput__FPC32TimedButtonControllerSectionInfoUif(const TimedButtonControllerSectionInfo *info, unsigned int buttons, float beat);

typedef struct BoolResult {
    unsigned char value;
} BoolResult;

static __inline__ BoolResult IsOnlyButton(unsigned int buttons, unsigned int mask)
{
    BoolResult result;

    result.value = (buttons & mask) && !(buttons & ~mask);
    return result;
}

void TimedButtonController_HandleInput__FP4Mobyf(Moby *moby, float time)
{
    TimedButtonData *data = moby->data;
    TimedButtonControllerSectionInfo *section = data->section;
    unsigned int pressed = CONTROLLER_GetButtonsPressed__FUi(0x80) & 0xFF;
    float beat = time - (float)section->firstBeat - 0.0f;
    int i;

    for (i = 1; i < 9; i++) {
        if (pressed & D_L02_0024A778[i - 1].mask) {
            if (i == 3) {
                if (!(pressed & 0x40)) {
                    continue;
                }
            } else if (i == 2) {
                if (!(pressed & 0x20)) {
                    continue;
                }
            }
            D_L02_00348F58[D_L02_0034940C] = beat;
            D_L02_00349318[D_L02_0034940C] = i;
            D_L02_0034940C = (D_L02_0034940C + 1) % 240;
        }
    }
    if (TimedButtonController_GetBeatsLeftForInput__FP4Moby(moby) <= 0.0f && data->result == 2) {
        float accuracy = 0.0f;

        if (D_L02_00348E5C > 0) {
            accuracy = (float)D_L02_00348E58 / (float)D_L02_00348E5C;
        }
        if (D_L02_0021237C != 0 || accuracy >= 0.75f) {
            data->result = 0;
            if (accuracy >= 0.9f) {
                if (GLOBALVARS_IncrementTimingAces__Fv() >= 3) {
                    GLOBALVARS_SetTimingAces__FUc(0);
                    GLOBALVARS_IncrementGlobalTimingDifficulty__Fv();
                }
            }
        } else {
            data->result = 1;
            GLOBALVARS_SetTimingAces__FUc(0);
            if (GLOBALVARS_IncrementTimingLosses__Fv() >= 4) {
                GLOBALVARS_SetTimingLosses__FUc(0);
                GLOBALVARS_DecrementGlobalTimingDifficulty__Fv();
            }
        }
    }
    if (D_L02_00348E60 < D_L02_00349428) {
        beat = beat * 2.0f - (float)D_L02_00348E60;
        if (D_L02_00348E48 != 0) {
            ButtonIcon *icon = &D_L02_0024A768[D_L02_00348E48];
            unsigned char held;

            D_L02_00348E50++;
            held = IsOnlyButton(CONTROLLER_GetButtonsDown__FUi(0x80) & 0xFF, icon->mask).value;
            if (held) {
                if (D_L02_0021238C == 0) {
                    D_L02_00212388++;
                    if (D_L02_00212388 >= 4) {
                        g_tbcDisplayHelpMessage = 1;
                    }
                }
                D_L02_0021238C = 1;
                D_L02_00348E4C++;
            } else {
                D_L02_0021238C = 0;
            }
            D_L02_00348E68[D_L02_00348E60] = held ? 5 : 6;
        }
        TimedButtonController_ProcessCurrentInput__FPC32TimedButtonControllerSectionInfoUif(section, pressed, beat);
    }
}
