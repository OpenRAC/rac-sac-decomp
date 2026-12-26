/* Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a button controller the active one of the dance: starts it when there is
 * none, or takes over from the current one once that has finished.
 */

typedef struct TimedButtonControllerSectionInfo TimedButtonControllerSectionInfo;
typedef struct SectionInput SectionInput;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
} Moby;

typedef struct DanceControllerState {
    Moby *active;                   /* 0x00 */
} DanceControllerState;

extern Moby *D_L07_0025BFC0;
extern int TimedButtonController_SwitchActiveController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
    Moby *controller, const TimedButtonControllerSectionInfo *sections, const SectionInput *inputs,
    unsigned char count);
extern void TimedButtonController_Start__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUcf(
    Moby *controller, const TimedButtonControllerSectionInfo *sections, const SectionInput *inputs,
    unsigned char count, float time);

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

int Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
    Moby *controller, const TimedButtonControllerSectionInfo *sections, const SectionInput *inputs,
    unsigned char count)
{
    DanceControllerState *state = D_L07_0025BFC0->state;

    if (state->active != 0) {
        if (!IsInMode(state->active, 6)) {
            return 0;
        }
        if (TimedButtonController_SwitchActiveController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                controller, sections, inputs, count)) {
            state->active = controller;
            return 1;
        }
        return 0;
    } else {
        state->active = controller;
        TimedButtonController_Start__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUcf(
            controller, sections, inputs, count, 0.0f);
    }
    return 1;
}
