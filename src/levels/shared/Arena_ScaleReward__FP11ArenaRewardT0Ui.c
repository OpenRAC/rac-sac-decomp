/* Arena_ScaleReward__FP11ArenaRewardT0Ui -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the reward of an arena challenge as it is given the n-th time: whole at first,
 * then only bolts, a quarter and a sixteenth of them. A reward that the player already
 * owns is turned into its bolts.
 */

typedef struct ArenaReward {
    int type;
    unsigned int bolts;
    unsigned int item;
    unsigned int mod;
} ArenaReward;

extern int G_levelId;
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern unsigned int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern unsigned int GLOBALVARS_HasTitaniumBoltBeenFound__FUiUi(unsigned int level, unsigned int bolt);

void Arena_ScaleReward__FP11ArenaRewardT0Ui(ArenaReward *out, ArenaReward *reward, unsigned int timesWon)
{
    float scale;

    *out = *reward;
    if (timesWon == 0) {
        int owned = 0;

        switch (out->type) {
        case -1:
        case 0:
            break;
        case 1:
            owned = GADGET_IsModInstalled__FUiUi(out->item, out->mod) != 0;
            break;
        case 2:
            owned = GADGET_PlayerHasGadget__FUi(out->item) != 0;
            break;
        case 3:
            owned = GLOBALVARS_HasTitaniumBoltBeenFound__FUiUi(G_levelId, out->item) != 0;
            break;
        }
        if (!owned)
            return;
    }
    scale = 1.0f;
    if (timesWon == 1)
        scale = 0.25f;
    else if (timesWon >= 2)
        scale = 0.0625f;
    out->type = 0;
    out->bolts = (unsigned int)(reward->bolts * scale);
}
