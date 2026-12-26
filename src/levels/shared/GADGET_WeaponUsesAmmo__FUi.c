/* GADGET_WeaponUsesAmmo__FUi -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether a gadget id is a weapon whose data definition has a
 * nonzero ammo field at 0x40; id 0x14 is never treated as an ammo weapon.
 */

struct GadgetDataDef {
    unsigned char pad00[0x40];
    int ammo40;                 /* 0x40 */
};

struct GadgetInfo;
extern struct GadgetInfo *GADGET_IsWeapon__FUi(unsigned int id);
extern struct GadgetDataDef *GADGET_GetDataDef__FUi(unsigned int id);

int GADGET_WeaponUsesAmmo__FUi(unsigned int id)
{
    if (GADGET_IsWeapon__FUi(id) == 0) {
        return 0;
    }
    if (id == 0x14) {
        return 0;
    }
    if (GADGET_GetDataDef__FUi(id) == 0) {
        return 0;
    }
    return GADGET_GetDataDef__FUi(id)->ammo40 != 0;
}
