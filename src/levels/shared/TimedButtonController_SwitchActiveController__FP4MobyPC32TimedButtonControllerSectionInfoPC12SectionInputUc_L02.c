/* TimedButtonController_SwitchActiveController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a section on a controller, on the next full bar when the controller
 * has no song of its own. Returns 0 when the controller or the section
 * description is missing.
 */

typedef struct TimedButtonParams {
    char pad_00[0x4];
    int song; /* 0x04 */
} TimedButtonParams;

typedef struct Moby {
    char pad_00[0x54];
    TimedButtonParams *params; /* 0x54 */
} Moby;

typedef struct SectionInfo {
    char pad_00[0x14];
    int firstBeat; /* 0x14 */
} SectionInfo;

extern float TimedButtonController_GetAbsoluteBeatValue__Fv(void);
extern float floorf(float x);
extern float D_L02_00348E64;
extern void TimedButtonController_Start__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUcf(Moby *moby, const SectionInfo *info, const void *inputs, unsigned char section, float offset);

/* Rounds a beat up to the start of a bar. */
static __inline__ int RoundUpToBar(int beat)
{
    int rest = beat & 3;

    if (rest != 0) {
        beat += 4;
        beat -= rest;
    }
    return beat;
}

int TimedButtonController_SwitchActiveController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *moby, const SectionInfo *info, const void *inputs, unsigned char section)
{
    int offset;

    if (moby == 0 || info == 0) {
        return 0;
    }
    offset = 0;
    if (moby->params->song < 0) {
        int beat = RoundUpToBar((int)floorf(TimedButtonController_GetAbsoluteBeatValue__Fv() + 0.5f) + info->firstBeat) - info->firstBeat;

        offset = beat - D_L02_00348E64;
    }
    TimedButtonController_Start__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUcf(moby, info, inputs, section, offset);
    return 1;
}
