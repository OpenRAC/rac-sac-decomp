/* MISSION_FulfillCondition__FUi19eMISSION_CONDITIONSUiUi -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a condition of a mission true: sets its flag, gives its gadget, opens its level or
 * marks its bolt as found.
 */

extern void GLOBAL_SetFlag__FUiUcUc(unsigned int flag, unsigned char value, unsigned char mask);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int flag, unsigned char value, unsigned char bit);
extern void GLOBAL_SetFlagBitU16__FUiUsUc(unsigned int flag, unsigned short value, unsigned char bit);
extern void GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int gadget, int status, int notify);
extern void GLOBALVARS_SetLevelSeen__FUi(unsigned int level);
extern void GLOBALVARS_SetCanGoToLevel__FUib(unsigned int level, int can);
extern void GLOBALVARS_SetTitaniumBoltAsFound__FUiUi(unsigned int level, unsigned int bolt);

static __inline__ int SectionOfChallenge(int challenge)
{
    return challenge != 0 ? (challenge - 1) / 3 + 1 : 0;
}

static __inline__ void SetChallengeWon(int challenge, unsigned int bit)
{
    int flag = (SectionOfChallenge(challenge) - 1) * 2;

    GLOBAL_SetFlagBitU16__FUiUsUc(flag, 1, bit);
    GLOBAL_SetFlagBitU16__FUiUsUc(flag + 126, 1, bit);
}

void MISSION_FulfillCondition__FUi19eMISSION_CONDITIONSUiUi(unsigned int mission, unsigned int condition, unsigned int id, unsigned int value)
{
    switch (condition) {
    case 0:
        GLOBAL_SetFlag__FUiUcUc(id, value, 0xFF);
        break;
    case 1:
        SetChallengeWon(id, value);
        break;
    case 2:
        GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(id, value, 1);
        break;
    case 4:
        GLOBALVARS_SetLevelSeen__FUi(id);
        break;
    case 5:
        GLOBALVARS_SetCanGoToLevel__FUib(id, 1);
        break;
    case 6:
        GLOBAL_SetFlagBit__FUiUcUc(id, 1, value);
        break;
    case 9:
        GLOBALVARS_SetTitaniumBoltAsFound__FUiUi(id, value);
        break;
    }
}
