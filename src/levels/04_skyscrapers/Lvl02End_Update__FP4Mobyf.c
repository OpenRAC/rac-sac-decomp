/* Lvl02End_Update__FP4Mobyf -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the level when the linked object is gone, through the closing movie the
 * first time, and then switches itself off.
 */

struct Moby;

typedef struct MobyLink {
    struct Moby *moby;
} MobyLink;

typedef struct Moby {
    char pad_00[0x54];
    MobyLink *params; /* 0x54 */
    char pad_58[0xC];
    unsigned int flags; /* 0x64 */
} Moby;

struct AglMovie;

extern int G_levelId;
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, unsigned char loop, void (*done)(void *), void *data, int priority, unsigned char skippable);
extern void Lvl02End_MovieFinishedCB__FPv(void *context);

static __inline__ int SectionOfChallenge(int challenge)
{
    return challenge != 0 ? (challenge - 1) / 3 + 1 : 0;
}

static __inline__ unsigned int IsChallengeWon(int challenge, unsigned int bit)
{
    return GLOBAL_GetFlagBitU16__FUiUc((SectionOfChallenge(challenge) - 1) * 2, bit);
}

void Lvl02End_Update__FP4Mobyf(Moby *self, float dt)
{
    if (!(self->params->moby->flags & 1)) {
        if (!IsChallengeWon(G_levelId, 2))
            VID_MovieRequest__FUibPFPv_vPviT1(2, 1, Lvl02End_MovieFinishedCB__FPv, 0, 0, 1);
        else
            Lvl02End_MovieFinishedCB__FPv(0);
        self->flags |= 0x10;
    }
}
