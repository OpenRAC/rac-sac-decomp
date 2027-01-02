/* GiveAmmo__17ClankVehicleHover20ClankVehicleAmmoType -- 272 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Refills the mines (type 0) or the torpedoes (type 1) of the hover vehicle and shows
 * how many were added, with a text of its own for a single one.
 */

typedef struct ClankVehicleHoverConfig {
    char pad_00[0x90];
    int singleTorpedoText;          /* 0x90 */
    int torpedoesText;              /* 0x94 */
} ClankVehicleHoverConfig;

typedef struct ClankVehicleHover {
    char pad_00[0xEC];
    ClankVehicleHoverConfig *config; /* 0xEC */
    char pad_F0[0xC];
    int torpedoes;                  /* 0xFC */
    int mines;                      /* 0x100 */
} ClankVehicleHover;

extern char D_L17_0032E6B0[];

extern char *GetStr__Fi(int id);
extern int sprintf(char *out, const char *format, ...);
extern void HUD_ShowOneLiner__FPCcbi(const char *text, int flag, int time);

void GiveAmmo__17ClankVehicleHover20ClankVehicleAmmoType(ClankVehicleHover *self, int type)
{
    ClankVehicleHoverConfig *config = self->config;
    unsigned char added;
    int text;

    switch (type) {
    case 0:
        added = 8 - self->mines;
        if (added != 0) {
            self->mines = 8;
            if (added == 1)
                sprintf(D_L17_0032E6B0, GetStr__Fi(0x1226), 1);
            else
                sprintf(D_L17_0032E6B0, GetStr__Fi(0x1227), added);
            HUD_ShowOneLiner__FPCcbi(D_L17_0032E6B0, 0, 75);
        }
        break;
    case 1:
        added = 12 - self->torpedoes;
        if (added != 0) {
            self->torpedoes = 12;
            text = added == 1 ? config->singleTorpedoText : config->torpedoesText;
            sprintf(D_L17_0032E6B0, GetStr__Fi(text), added);
            HUD_ShowOneLiner__FPCcbi(D_L17_0032E6B0, 0, 75);
        }
        break;
    }
}
