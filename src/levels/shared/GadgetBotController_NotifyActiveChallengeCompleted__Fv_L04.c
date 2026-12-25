/* GadgetBotController_NotifyActiveChallengeCompleted__Fv -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pays the reward of the challenge just won and records the win. After the first
 * challenge of a level it also starts a movie on levels 4 and 20, unless a flag
 * bit says that the matching challenge is won already, or sets a flag on level
 * 28. The movie object that the request returns is not used. The original also
 * tests the constant divisor 3 for zero, although the quotient is already known.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

typedef struct GlobalVars {
    char pad_00[0xEC8];
    int bolts;                      /* 0xEC8 */
} GlobalVars;

typedef struct LevelId {
    int value;                      /* 0x00 */
} LevelId;

extern Moby *D_L04_00289C94;
extern LevelId G_levelId;
extern GlobalVars *pGV;
extern int g_gbc_last_bolt_reward;

extern int GadgetBotController_GetActiveChallengeId__Fv(void);
extern int GadgetBotGlobal_GetBoltRewardForChallenge__FUiUi(unsigned int section, unsigned int level);
extern void GadgetBotGlobal_SetChallengeWon__FUiUi(unsigned int section, unsigned int level);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, unsigned char loop, void (*done)(void *), void *data, int priority, unsigned char skippable);

static __inline__ unsigned int IsChallengeWon(int challenge, int perSection, unsigned char bit)
{
    return GLOBAL_GetFlagBitU16__FUiUc((challenge - 1) / perSection * 2, bit);
}

void GadgetBotController_NotifyActiveChallengeCompleted__Fv(void)
{
    unsigned int challenge;
    int reward;

    D_L04_00289C94->mode = 1;
    challenge = GadgetBotController_GetActiveChallengeId__Fv();
    reward = GadgetBotGlobal_GetBoltRewardForChallenge__FUiUi(challenge, G_levelId.value);
    pGV->bolts += reward;
    g_gbc_last_bolt_reward = reward;
    GadgetBotGlobal_SetChallengeWon__FUiUi(challenge, G_levelId.value);
    if (GadgetBotController_GetActiveChallengeId__Fv() == 0) {
        if (G_levelId.value == 4) {
            if (!IsChallengeWon(4, 3, 1))
                VID_MovieRequest__FUibPFPv_vPviT1(1, 1, 0, 0, 0, 1);
        } else if (G_levelId.value == 20) {
            if (!IsChallengeWon(20, 3, 2))
                VID_MovieRequest__FUibPFPv_vPviT1(2, 1, 0, 0, 0, 1);
        } else if (G_levelId.value == 28) {
            GLOBAL_SetFlagBit__FUiUcUc(0xB6, 1, 0);
        }
    }
}
