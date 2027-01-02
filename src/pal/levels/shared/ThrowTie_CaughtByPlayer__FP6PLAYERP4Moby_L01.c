/* ThrowTie_CaughtByPlayer__FP6PLAYERP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Gives the caught tie back as ammunition and removes the thrown one.
 */

typedef struct PLAYER PLAYER;
typedef struct Moby Moby;

typedef struct GadgetDef {
    char pad_00[0x40];
    unsigned int maxAmmo;                   /* 0x40 */
} GadgetDef;

typedef struct GadgetData {
    char pad_00[0x60];
    unsigned int ammo;                      /* 0x60 */
} GadgetData;

extern GadgetDef *GADGET_GetDataDef__FUi(unsigned int gadget);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void HUD_SetAmmoCounterAmmount__Fi(int amount);
extern void HUD_ShowAmmoCounter__Fi(int frames);
extern void ThrowTie_Finished__FP4Moby(Moby *moby);

void ThrowTie_CaughtByPlayer__FP6PLAYERP4Moby(PLAYER *player, Moby *moby)
{
    GadgetDef *def = GADGET_GetDataDef__FUi(11);
    GadgetData *data = GADGET_GetData__FUi(11);

    if (data->ammo < def->maxAmmo) {
        data->ammo++;
        HUD_SetAmmoCounterAmmount__Fi(data->ammo);
        HUD_ShowAmmoCounter__Fi(75);
    }
    ThrowTie_Finished__FP4Moby(moby);
}
