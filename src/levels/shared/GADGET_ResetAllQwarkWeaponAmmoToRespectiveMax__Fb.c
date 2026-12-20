/* GADGET_ResetAllQwarkWeaponAmmoToRespectiveMax__Fb -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the Qwark weapon slots (ids 19 to 21). For each slot that holds a
 * weapon, the weapon's ammo field takes the default value from the gadget
 * data, except slot 20 which is cleared when the reset flag is set.
 */

struct GadgetDef {
    unsigned char pad_00[0x40];
    int defaultAmmo;               /* 0x40 */
};

struct GadgetWeapon {
    unsigned char pad_00[0x60];
    int ammo;                      /* 0x60 */
};

extern struct GadgetWeapon *GADGET_IsWeapon__FUi(unsigned int id);
extern struct GadgetDef *GADGET_GetDataDef__FUi(unsigned int index);

void GADGET_ResetAllQwarkWeaponAmmoToRespectiveMax__Fb(int reset_special)
{
    unsigned int id;

    for (id = 19; id < 22; id++) {
        struct GadgetWeapon *weapon = GADGET_IsWeapon__FUi(id);

        if (weapon) {
            if (id == 20) {
                if (reset_special)
                    weapon->ammo = 0;
            } else {
                struct GadgetDef *def = GADGET_GetDataDef__FUi(id);

                if (def)
                    weapon->ammo = def->defaultAmmo;
            }
        }
    }
}
