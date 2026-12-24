/* Lvl02Controller_Update__FP4Mobyf -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the second segment of the level once: plays its movie the first time,
 * otherwise releases the gadget bot controller at once.
 */

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase; /* 0x46 */
    char pad_47[0x1D];
    int flags; /* 0x64 */
} Moby;

struct AglMovie;

extern int G_levelId;
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, unsigned char loop, void (*done)(void *), void *data, int priority, unsigned char skippable);
extern unsigned char Lvl02Controller_GetActiveSegment__Fv(void);
extern void Lvl02Controller_MovieFinishedCB__FPv(void *context);
extern Moby *GadgetBotController_GetInstance__Fv(void);

static __inline__ int SectionOfChallenge(int challenge)
{
    return challenge != 0 ? (challenge - 1) / 3 + 1 : 0;
}

static __inline__ unsigned int IsChallengeWon(int challenge, unsigned int bit)
{
    return GLOBAL_GetFlagBitU16__FUiUc((SectionOfChallenge(challenge) - 1) * 2, bit);
}

static __inline__ int IsActiveSegment(int segment)
{
    return Lvl02Controller_GetActiveSegment__Fv() == segment;
}

void Lvl02Controller_Update__FP4Mobyf(Moby *self, float dt)
{
    if (self->phase != 0) {
        if (!IsActiveSegment(1)) {
            if (!IsChallengeWon(G_levelId, 0)) {
                VID_MovieRequest__FUibPFPv_vPviT1(0, 0, Lvl02Controller_MovieFinishedCB__FPv, 0, 0, 1);
            } else {
                GadgetBotController_GetInstance__Fv()->flags &= ~0x10;
            }
            self->phase = 0;
        }
    }
}
