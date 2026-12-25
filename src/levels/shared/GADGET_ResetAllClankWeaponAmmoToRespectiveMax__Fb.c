/* GADGET_ResetAllClankWeaponAmmoToRespectiveMax__Fb -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refills every Clank weapon to the default ammo of its definition. One weapon is left alone
 * unless the caller asks for it as well.
 */

typedef struct GadgetDef {
    unsigned char pad_00[0x40];
    int defaultAmmo;                        /* 0x40 */
} GadgetDef;

typedef struct GadgetWeapon {
    unsigned char pad_00[0x60];
    int ammo;                               /* 0x60 */
} GadgetWeapon;

extern GadgetWeapon *GADGET_IsWeapon__FUi(unsigned int id);
extern GadgetDef *GADGET_GetDataDef__FUi(unsigned int id);

void GADGET_ResetAllClankWeaponAmmoToRespectiveMax__Fb(int resetSpecial)
{
    unsigned int id;

    for (id = 11; id < 19; id++) {
        if (resetSpecial || id != 17) {
            GadgetWeapon *weapon = GADGET_IsWeapon__FUi(id);

            if (weapon) {
                GadgetDef *def = GADGET_GetDataDef__FUi(id);

                if (def) {
                    weapon->ammo = def->defaultAmmo;
                }
            }
        }
    }
}
