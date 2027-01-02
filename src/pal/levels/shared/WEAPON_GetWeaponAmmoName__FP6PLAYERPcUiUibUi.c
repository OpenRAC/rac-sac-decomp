/* WEAPON_GetWeaponAmmoName__FP6PLAYERPcUiUibUi -- 244 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Writes the name of a weapon's ammunition, singular or plural. Except for one
 * gadget the name of the weapon itself is part of it.
 */

struct PLAYER;

/* The text ids that make up the names of a gadget. */
typedef struct GadgetNameInfo {
    int name;                               /* 0x00 */
    int field_04;                           /* 0x04 */
    int prefix;                             /* 0x08 */
    int suffix;                             /* 0x0C */
    int severalModsPrefix;                  /* 0x10 */
    int ammoName;                           /* 0x14 */
    int ammoNamePlural;                     /* 0x18 */
} GadgetNameInfo;

extern GadgetNameInfo *GADGET_GetGadgetNameInfo__FUiUi(unsigned int gadget, unsigned int level);
extern char *GetStr__Fi(int id);
extern char *strncpy(char *dst, const char *src, unsigned int size);
extern void HUD_SprintReorderTag__FPcUiUiT0N20(char *buf, unsigned int size, unsigned int format, char *a, char *b, char *c);
extern void WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(struct PLAYER *player, char *out, unsigned int gadget, unsigned int level, int brief, unsigned int size);

void WEAPON_GetWeaponAmmoName__FP6PLAYERPcUiUibUi(struct PLAYER *player, char *out, unsigned int gadget, unsigned int level, int plural, unsigned int size)
{
    char weaponName[0x80];
    GadgetNameInfo *info = GADGET_GetGadgetNameInfo__FUiUi(gadget, level);

    if (gadget == 0x12) {
        strncpy(out, GetStr__Fi(plural ? info->ammoNamePlural : info->ammoName), size);
    } else {
        WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(player, weaponName, gadget, level, 1, sizeof(weaponName));
        HUD_SprintReorderTag__FPcUiUiT0N20(out, size, 0x13B, weaponName,
                                           GetStr__Fi(plural ? info->ammoNamePlural : info->ammoName), 0);
    }
}
