/* func_L01_0287C0 -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a condition of a mission is true.
 */

typedef int (*ConditionCheck)(void);
typedef int (*ConditionValueCheck)(unsigned int value);
extern unsigned int GLOBAL_GetFlag__FUiUc(unsigned int flag, unsigned char mask);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int GLOBALVARS_HasLevelBeenSeen__FUi(unsigned int level);
extern int GLOBALVARS_CanGoToLevel__FUi(unsigned int level);
extern int GLOBALVARS_HasTitaniumBoltBeenFound__FUiUi(unsigned int level, unsigned int bolt);

static __inline__ int SectionOfChallenge(int challenge)
{
    return challenge != 0 ? (challenge - 1) / 3 + 1 : 0;
}

static __inline__ unsigned int IsChallengeWon(int challenge, unsigned int bit)
{
    return GLOBAL_GetFlagBitU16__FUiUc((SectionOfChallenge(challenge) - 1) * 2, bit);
}

int func_L01_0287C0(unsigned int mission, unsigned int condition, unsigned int id, unsigned int value)
{
    int result = 0;

    switch (condition) {
    case 0:
        result = GLOBAL_GetFlag__FUiUc(id, value) != 0;
        break;
    case 1:
        result = IsChallengeWon(id, value) != 0;
        break;
    case 2:
        result = GADGET_PlayerHasGadget__FUi(id);
        break;
    case 3:
        if (id != 0)
            return ((ConditionCheck)id)();
        break;
    case 4:
        result = GLOBALVARS_HasLevelBeenSeen__FUi(id);
        break;
    case 5:
        result = GLOBALVARS_CanGoToLevel__FUi(id);
        break;
    case 6:
        result = GLOBAL_GetFlagBit__FUiUc(id, value) != 0;
        break;
    case 7:
        result = 0;
        break;
    case 8:
        if (id != 0)
            return ((ConditionValueCheck)id)(value);
        break;
    case 9:
        if (id != 0)
            return GLOBALVARS_HasTitaniumBoltBeenFound__FUiUi(id, value);
        break;
    }
    return result;
}
