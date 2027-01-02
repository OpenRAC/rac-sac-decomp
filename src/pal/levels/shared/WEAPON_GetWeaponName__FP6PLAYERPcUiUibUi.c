/* WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi -- 412 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Writes the full name of a weapon: the prefix of its level or of the mods
 * installed in it, the name and, unless a brief form is wanted, the suffix.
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

typedef struct ItemDef {
    char pad_00[0x18];
    int prefix;                             /* 0x18 */
} ItemDef;

extern GadgetNameInfo *GADGET_GetGadgetNameInfo__FUiUi(unsigned int gadget, unsigned int level);
extern char *GetStr__Fi(int id);
extern char *strncpy(char *dst, const char *src, unsigned int size);
extern void HUD_SprintReorderTag__FPcUiUiT0N20(char *buf, unsigned int size, unsigned int format, char *a, char *b, char *c);
extern unsigned int GADGET_GetModId__FUiUi(unsigned int gadget, unsigned int slot);
extern ItemDef *GADGET_GetModDef__FUi(unsigned int mod);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);

void WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(struct PLAYER *player, char *out, unsigned int gadget, unsigned int level, int brief, unsigned int size)
{
    char text[0x80];
    GadgetNameInfo *info = GADGET_GetGadgetNameInfo__FUiUi(gadget, level);
    int name = info->name;
    int prefix = info->prefix;

    if (prefix == 0) {
        int found = 0;
        unsigned int i;

        for (i = 0; i < 3; i++) {
            unsigned int mod = GADGET_GetModId__FUiUi(gadget, i);
            ItemDef *def = GADGET_GetModDef__FUi(mod);

            if (def != 0 && def->prefix != 0 && GADGET_IsModInstalled__FUiUi(gadget, mod)) {
                if (found) {
                    prefix = info->severalModsPrefix;
                    break;
                }
                prefix = def->prefix;
                found = 1;
            }
        }
    }
    if (prefix != 0) {
        char *prefixText = GetStr__Fi(prefix);

        HUD_SprintReorderTag__FPcUiUiT0N20(text, sizeof(text), 0x139, prefixText, GetStr__Fi(name), 0);
    } else {
        strncpy(text, GetStr__Fi(name), sizeof(text));
    }
    if (info->suffix != 0 && !brief) {
        HUD_SprintReorderTag__FPcUiUiT0N20(out, size, 0x13A, text, GetStr__Fi(info->suffix), 0);
    } else {
        strncpy(out, text, size);
    }
}
