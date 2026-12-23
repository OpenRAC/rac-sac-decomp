/* func_L01_040330 -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands out the reward of an arena challenge, scaled by the number of times
 * it was won, and requests an automatic save.
 */

typedef struct ArenaReward {
    int type;           /* 0x00 */
    int bolts;          /* 0x04 */
    unsigned int item;  /* 0x08 */
    unsigned int mod;   /* 0x0C */
} ArenaReward;

typedef struct GlobalVars {
    char pad_000[0xEC8];
    int bolts; /* 0xEC8 */
} GlobalVars;

extern int G_levelId;
extern GlobalVars *pGV;
extern int g_wrench_wrenchPower;
extern ArenaReward *Arena_GetReward__FUi(unsigned int challenge);
extern unsigned int Arena_GetWinCount__FUiUi(unsigned int level, unsigned int challenge);
extern void Arena_ScaleReward__FP11ArenaRewardT0Ui(ArenaReward *out, ArenaReward *reward, unsigned int wins);
extern int GADGET_InstallMod__FUiUi(unsigned int slot, unsigned int mod);
extern unsigned int GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int gadget, int status, int notify);
extern void Wrench_SetWrenchPower__FUi(unsigned int power);
extern void GLOBALVARS_SetTitaniumBoltAsFound__FUiUi(unsigned int level, unsigned int bolt);
extern void MEMCARDCLIENT_RequestAutoSave__Fib(int level, int force);

void func_L01_040330(unsigned int level, unsigned int challenge)
{
    ArenaReward reward;
    ArenaReward *base = Arena_GetReward__FUi(challenge);

    Arena_ScaleReward__FP11ArenaRewardT0Ui(&reward, base, Arena_GetWinCount__FUiUi(level, challenge));
    switch (reward.type) {
    case 0:
        pGV->bolts += reward.bolts;
        break;
    case 1:
        GADGET_InstallMod__FUiUi(reward.item, reward.mod);
        break;
    case 2:
        GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(reward.item, 1, 0);
        if (g_wrench_wrenchPower == 0 && reward.item >= 28 && reward.item < 32) {
            Wrench_SetWrenchPower__FUi(reward.item);
        }
        break;
    case 3:
        GLOBALVARS_SetTitaniumBoltAsFound__FUiUi(level, reward.item);
        break;
    }
    MEMCARDCLIENT_RequestAutoSave__Fib(G_levelId, 0);
}
