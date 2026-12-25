/* TimedButtonController_GetBeatsLeftForInput__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how many beats remain until the end of the current section.
 */

typedef struct Section {
    char pad_00[0x14];
    int firstBeat;                          /* 0x14 */
} Section;

typedef struct TimedButtonData {
    Section *section;                       /* 0x00 */
} TimedButtonData;

typedef struct Moby {
    char pad_00[0x58];
    TimedButtonData *data;                  /* 0x58 */
} Moby;

extern int D_L02_00349428;
extern float TimedButtonController_GetBeatValue__Fv(void);

float TimedButtonController_GetBeatsLeftForInput__FP4Moby(Moby *moby)
{
    Section *section = moby->data->section;
    float beat = TimedButtonController_GetBeatValue__Fv();

    return (float)(D_L02_00349428 / 2 + section->firstBeat) - beat;
}
