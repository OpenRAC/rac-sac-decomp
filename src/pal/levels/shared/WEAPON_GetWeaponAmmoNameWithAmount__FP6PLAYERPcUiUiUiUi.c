/* WEAPON_GetWeaponAmmoNameWithAmount__FP6PLAYERPcUiUiUiUi -- 136 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Writes the name of a weapon's ammo together with an amount, in the word
 * order of the current language.
 */

typedef struct PLAYER PLAYER;

extern const char D_L01_00292DD8[];
extern void WEAPON_GetWeaponAmmoName__FP6PLAYERPcUiUibUi(PLAYER *player, char *out, unsigned int gadget,
    unsigned int level, int plural, unsigned int size);
extern int sprintf(char *out, const char *format, ...);
extern void HUD_SprintReorderTag__FPcUiUiT0N20(char *out, unsigned int size, unsigned int tag, char *arg1,
    char *arg2, char *arg3);

void WEAPON_GetWeaponAmmoNameWithAmount__FP6PLAYERPcUiUiUiUi(PLAYER *player, char *out, unsigned int gadget,
    unsigned int level, unsigned int amount, unsigned int size)
{
    char name[128];
    char number[16];

    WEAPON_GetWeaponAmmoName__FP6PLAYERPcUiUibUi(player, name, gadget, level, amount != 1, sizeof(name));
    sprintf(number, D_L01_00292DD8, amount);
    HUD_SprintReorderTag__FPcUiUiT0N20(out, size, 0x74B, number, name, 0);
}
