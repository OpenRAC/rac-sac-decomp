/* CanActivate__20WeaponNoAnimIfNoAmmo -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the weapon is in the configured mode and the configured
 * gadget has no ammo left.
 */

typedef struct PLAYER PLAYER;

typedef struct GadgetData {
    char pad_00[0x60];
    int ammo;            /* 0x60 */
} GadgetData;

typedef struct WeaponNoAnimIfNoAmmoConfig {
    unsigned int gadget; /* 0x00 */
    int mode;            /* 0x04 */
} WeaponNoAnimIfNoAmmoConfig;

typedef struct WeaponStateMachine {
    char pad_00[0x10];
    PLAYER *player;      /* 0x10 */
} WeaponStateMachine;

typedef struct WeaponNoAnimIfNoAmmo {
    int unk_00;
    WeaponStateMachine *machine; /* 0x04 */
    void *vtable;                /* 0x08 */
    WeaponNoAnimIfNoAmmoConfig *config;        /* 0x0C */
} WeaponNoAnimIfNoAmmo;

extern int WEAPON_GetCurrWeapMode__FP6PLAYER(PLAYER *player);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);

int CanActivate__20WeaponNoAnimIfNoAmmo(WeaponNoAnimIfNoAmmo *self)
{
    if (WEAPON_GetCurrWeapMode__FP6PLAYER(self->machine->player) == self->config->mode) {
        return GADGET_GetData__FUi(self->config->gadget)->ammo == 0;
    }
    return 0;
}
