/* GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the weapon experience earned for the damage done to a moby and
 * gives it to the player's gadget, returning what the gadget update returns.
 */

typedef struct PLAYER PLAYER;
typedef struct Moby Moby;

typedef struct DamageInfo {
    int type;                       /* 0x0 */
} DamageInfo;

extern float MOBY_ComputeWeaponXP__FPC4MobyRC10DamageInfo(const Moby *moby, const DamageInfo *info);
extern int GU_GiveGadgetXP__FP6PLAYERUiUi(PLAYER *player, unsigned int gadget, unsigned int xp);

int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget,
                                                    Moby *moby, DamageInfo info)
{
    return GU_GiveGadgetXP__FP6PLAYERUiUi(player, gadget,
                                          MOBY_ComputeWeaponXP__FPC4MobyRC10DamageInfo(moby, &info));
}
