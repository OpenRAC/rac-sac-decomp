/* Level08MovieController_Init__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the trigger of the movie controller. The first movie is only due on
 * the first visit, while the section of this level has not been won.
 */

struct TriggerLink;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    struct TriggerLink *params; /* 0x54 */
} Moby;

extern unsigned char g_moby_firstInit;
extern int G_levelId;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);

/* The section a challenge belongs to; three challenges make a section. */
static __inline__ int SectionOfChallenge(int challenge)
{
    return challenge != 0 ? (challenge - 1) / 3 + 1 : 0;
}

static __inline__ unsigned int IsChallengeWon(int challenge, unsigned int bit)
{
    return GLOBAL_GetFlagBitU16__FUiUc((SectionOfChallenge(challenge) - 1) * 2, bit);
}

int Level08MovieController_Init__FP4Moby(Moby *self)
{
    MOBY_InitTriggerLink__FP11TriggerLink(self->params);
    if (g_moby_firstInit && !IsChallengeWon(G_levelId, 0)) {
        self->phase = 0;
    } else {
        self->phase = 1;
    }
    return 1;
}
