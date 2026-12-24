/* Lvl01Timing09_SwitchLevel__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Completes the level and leaves it, through the closing movie the first time.
 */

struct AglMovie;
struct Moby;

extern int G_levelId;
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, unsigned char loop, void (*done)(void *), void *data, int priority, unsigned char skippable);
extern void LEVEL_OnSuccessfulCompletion__Fv(void);
extern void Lvl01Timing09_MovieFinishedCB__FPv(void *context);

static __inline__ int SectionOfChallenge(int challenge)
{
    return challenge != 0 ? (challenge - 1) / 3 + 1 : 0;
}

static __inline__ unsigned int IsChallengeWon(int challenge, unsigned int bit)
{
    return GLOBAL_GetFlagBitU16__FUiUc((SectionOfChallenge(challenge) - 1) * 2, bit);
}

void Lvl01Timing09_SwitchLevel__FP4Moby(struct Moby *self)
{
    LEVEL_OnSuccessfulCompletion__Fv();
    if (!IsChallengeWon(G_levelId, 2))
        VID_MovieRequest__FUibPFPv_vPviT1(2, 1, Lvl01Timing09_MovieFinishedCB__FPv, self, 0, 1);
    else
        Lvl01Timing09_MovieFinishedCB__FPv(self);
}
