/* IsSkinUnlocked__F12SPHeroSkinId -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a hero skin may be chosen: some come with the story, some with a won
 * vehicle challenge, and all of the latter when the game is replayed.
 */

extern unsigned int GLOBAL_GetFlag__FUiUc(unsigned int flag, unsigned char mask);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern int GLOBALVARS_IsInReplayMode__Fv(void);

static __inline__ int SectionOfChallenge(int challenge)
{
    return challenge != 0 ? (challenge - 1) / 3 + 1 : 0;
}

static __inline__ unsigned int IsChallengeWon(int challenge, unsigned char bit)
{
    return GLOBAL_GetFlagBitU16__FUiUc((SectionOfChallenge(challenge) - 1) * 2, bit);
}

int IsSkinUnlocked__F12SPHeroSkinId(int skin)
{
    int unlocked;

    switch (skin) {
    case 17:
        return GLOBAL_GetFlag__FUiUc(0xC4, 0xFF) != 0;
    case 13:
        return GLOBALVARS_IsInReplayMode__Fv();
    case 2:
        unlocked = 0;
        if (GLOBAL_GetFlagBit__FUiUc(0xB3, 1) || GLOBALVARS_IsInReplayMode__Fv())
            unlocked = 1;
        return unlocked;
    case 7:
        return 0;
    case 12:
        unlocked = 0;
        if (IsChallengeWon(13, 3) || GLOBALVARS_IsInReplayMode__Fv())
            unlocked = 1;
        return unlocked;
    case 19:
        unlocked = 0;
        if (IsChallengeWon(25, 4) || GLOBALVARS_IsInReplayMode__Fv())
            unlocked = 1;
        return unlocked;
    case 3:
    case 4:
    case 5:
    case 6:
        return GLOBAL_GetFlag__FUiUc(0xCF, 0xFF) != 0;
    default:
        return 1;
    }
}
