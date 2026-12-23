/* Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands the timed button section over to a new controller, provided the level
 * has a timing controller and the previous one, if any, is finished.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                 /* +0x45 */
    char pad_46[0x64 - 0x46];
    unsigned int flags;                 /* +0x64 */
} Moby;

struct TimedButtonControllerSectionInfo;
struct SectionInput;

extern struct Moby *D_L02_002120D0;

extern int TimedButtonController_SwitchActiveController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
    Moby *moby, const struct TimedButtonControllerSectionInfo *info,
    const struct SectionInput *input, unsigned char flag);

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

int Lvl01TimingController_SwitchActiveController__FP4MobyT0PC32TimedButtonControllerSectionInfoPC12SectionInputUc(
    Moby *from, Moby *to, const struct TimedButtonControllerSectionInfo *info,
    const struct SectionInput *input, unsigned char flag)
{
    if (D_L02_002120D0 == 0 || (from != 0 && (!(from->flags & 1) || !IsInMode(from, 6)))) {
        return 0;
    }
    return TimedButtonController_SwitchActiveController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
        to, info, input, flag);
}
