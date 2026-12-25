/* TimedButtonController_ProcessCurrentInput__FPC32TimedButtonControllerSectionInfoUif -- 680 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Judges the current note of the rhythm game against the pressed buttons and its
 * distance in half beats: marks it as missed, wrong, badly timed or hit, takes
 * the press that hit it out of the input history and moves on to the next note.
 * The history search wraps from entry 0 to 240, one past the last entry, as the
 * original does. It looks a recorded button up one entry further in the icon
 * table than the current note's button, also as the original does.
 */

typedef struct TimedButtonControllerSectionInfo TimedButtonControllerSectionInfo;

typedef struct ButtonIcon {
    unsigned int texture;                   /* 0x00 */
    int row;                                /* 0x04 */
    unsigned int mask;                      /* 0x08 */
    int unk_0C;                             /* 0x0C */
} ButtonIcon;

extern ButtonIcon D_L02_0024A778[];
extern unsigned char D_L02_00348E68[];
extern unsigned char *D_L02_00349424;
extern int D_L02_00348E60;
extern int D_L02_00348E48;
extern int D_L02_00348E4C;
extern int D_L02_00348E50;
extern int D_L02_0034940C;
extern unsigned char D_L02_00349318[];
extern float D_L02_00212380;
extern void TimedButtonController_AdvanceCurrentInput__FPC32TimedButtonControllerSectionInfo(const TimedButtonControllerSectionInfo *info);
extern void TimedButtonController_RegisterIncorrectPress__Fv(void);
extern void TimedButtonController_RegisterCorrectPress__Fv(void);

typedef struct BoolResult {
    unsigned char value;
} BoolResult;

static __inline__ BoolResult IsOnlyButton(unsigned int buttons, unsigned int mask)
{
    BoolResult result;

    result.value = (buttons & mask) && !(buttons & ~mask);
    return result;
}

static __inline__ int WrapBelow(int value, int low, int high)
{
    return value > low ? value : high;
}

static __inline__ void ConsumeInput(unsigned int buttons)
{
    int input = D_L02_0034940C;
    unsigned int i;

    for (i = 0; i < 240; i++) {
        if (D_L02_0024A778[D_L02_00349318[input]].mask == buttons) {
            D_L02_00349318[input] = 0;
            break;
        }
        input--;
        input = WrapBelow(input, -1, 240);
    }
}

void TimedButtonController_ProcessCurrentInput__FPC32TimedButtonControllerSectionInfoUif(const TimedButtonControllerSectionInfo *info, unsigned int buttons, float beat)
{
    float distance = __builtin_fabsf(beat);

    if (beat > 0.5f) {
        D_L02_00348E68[D_L02_00348E60] = 2;
        TimedButtonController_AdvanceCurrentInput__FPC32TimedButtonControllerSectionInfo(info);
        TimedButtonController_RegisterIncorrectPress__Fv();
    } else if (beat >= -1.0f) {
        unsigned char note = D_L02_00349424[D_L02_00348E60];
        int kind = note >> 4;
        int button = note & 0xF;

        if (kind != 0 && kind != 3) {
            if (kind == 4) {
                if (beat >= 0.0f) {
                    float ratio = (float)D_L02_00348E4C / (float)D_L02_00348E50;

                    D_L02_00348E48 = 0;
                    if (ratio >= 0.8f) {
                        TimedButtonController_RegisterCorrectPress__Fv();
                        D_L02_00348E68[D_L02_00348E60] = 1;
                    } else {
                        D_L02_00348E68[D_L02_00348E60] = 3;
                        TimedButtonController_RegisterIncorrectPress__Fv();
                    }
                    TimedButtonController_AdvanceCurrentInput__FPC32TimedButtonControllerSectionInfo(info);
                }
            } else {
                unsigned int mask = D_L02_0024A778[button - 1].mask;
                int inTime = distance <= D_L02_00212380;
                unsigned char pressed = IsOnlyButton(buttons, mask).value;

                if (pressed) {
                    if (inTime) {
                        ConsumeInput(buttons);
                        D_L02_00348E68[D_L02_00348E60] = 1;
                        TimedButtonController_RegisterCorrectPress__Fv();
                    } else {
                        D_L02_00348E68[D_L02_00348E60] = 4;
                        TimedButtonController_RegisterIncorrectPress__Fv();
                    }
                    TimedButtonController_AdvanceCurrentInput__FPC32TimedButtonControllerSectionInfo(info);
                } else if (buttons != 0) {
                    D_L02_00348E68[D_L02_00348E60] = 3;
                    TimedButtonController_AdvanceCurrentInput__FPC32TimedButtonControllerSectionInfo(info);
                    TimedButtonController_RegisterIncorrectPress__Fv();
                }
            }
        }
    }
}
