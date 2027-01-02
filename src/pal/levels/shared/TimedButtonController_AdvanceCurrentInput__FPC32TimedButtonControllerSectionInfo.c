/* TimedButtonController_AdvanceCurrentInput__FPC32TimedButtonControllerSectionInfo -- 216 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Leaves the current note of the rhythm game: when it starts a hold, records the
 * held button, clears the hold counters and works out how many frames the hold
 * lasts, then moves on to the next note.
 */

typedef struct TimedButtonControllerSectionInfo TimedButtonControllerSectionInfo;

extern unsigned char *D_L02_00349424;
extern int D_L02_00349428;
extern int D_L02_00348E60;
extern int D_L02_00348E48;
extern int D_L02_00348E4C;
extern int D_L02_00348E50;
extern int D_L02_00348E54;
extern int D_L02_00212388;
extern int D_L02_0021238C;
extern void TimedButtonController_SetCurrentInputToNextValid__FPC32TimedButtonControllerSectionInfo(const TimedButtonControllerSectionInfo *info);

void TimedButtonController_AdvanceCurrentInput__FPC32TimedButtonControllerSectionInfo(const TimedButtonControllerSectionInfo *info)
{
    const unsigned char *notes = D_L02_00349424;
    unsigned char note = notes[D_L02_00348E60];

    if (note >> 4 == 2) {
        int last = -1;
        int i;

        D_L02_00348E48 = note & 0xF;
        D_L02_00348E4C = 0;
        D_L02_00348E50 = 0;
        D_L02_00212388 = 0;
        D_L02_0021238C = 0;
        for (i = D_L02_00348E60; i < D_L02_00349428; i++) {
            if (notes[i] >> 4 == 4) {
                last = i;
            }
        }
        D_L02_00348E54 = (last - D_L02_00348E60) / 2 * 25;
    }
    TimedButtonController_SetCurrentInputToNextValid__FPC32TimedButtonControllerSectionInfo(info);
}
