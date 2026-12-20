/* GADGET_ResetAllRatchetWeaponAmmoToRespectiveMax__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the weapon slots 1 to 10. For each slot that holds a weapon, the
 * weapon's ammo field takes the default value from the gadget data.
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

void GADGET_ResetAllRatchetWeaponAmmoToRespectiveMax__Fv(void)
{
    unsigned int id;

    for (id = 1; id < 11; id++) {
        struct GadgetWeapon *weapon = GADGET_IsWeapon__FUi(id);

        if (weapon) {
            struct GadgetDef *def = GADGET_GetDataDef__FUi(id);

            if (def)
                weapon->ammo = def->defaultAmmo;
        }
    }
}
