/* GU_GiveGadgetXP__FP6PLAYERUiUi -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Awards experience to a gadget; when it is accepted, refreshes the active
 * player's weapon mesh and starts the level-up countdown.
 */

struct PLAYER;

extern struct PLAYER *g_pActivePlayer;

extern int GADGET_GetsXP__FUiUib(unsigned int gadget, unsigned int xp, int notify);
extern void WEAPON_RefreshWeaponMeshGroupIfCurrentWeapon__FP6PLAYERUi(struct PLAYER *player, unsigned int gadget);
extern void UPDATE_CountdownToWeaponLevelup__FUi(unsigned int gadget);

int GU_GiveGadgetXP__FP6PLAYERUiUi(struct PLAYER *player, unsigned int gadget, unsigned int xp)
{
    struct PLAYER *active = g_pActivePlayer;
    int result = GADGET_GetsXP__FUiUib(gadget, xp, 1);

    if (result) {
        WEAPON_RefreshWeaponMeshGroupIfCurrentWeapon__FP6PLAYERUi(active, gadget);
        UPDATE_CountdownToWeaponLevelup__FUi(gadget);
    }
    return result;
}
