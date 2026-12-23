/* VehicleEnemy_KilledFlavor__Fv -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Now and then shows one of three messages after an enemy vehicle was destroyed.
 */

extern int G_levelId;

extern int HUDHELP_IsHelpShowing__Fv(void);
extern int rand(void);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int unk_3,
    int unk_4);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

void VehicleEnemy_KilledFlavor__Fv(void)
{
    if (!HUDHELP_IsHelpShowing__Fv()) {
        float chance = rand() * (1.0f / 2147483648.0f);

        if (chance < 0.04f) {
            SHOW_HELP("ht_vehicle_kill1", -0x193);
        } else if (chance < 0.08f) {
            SHOW_HELP("ht_vehicle_kill2", -0x194);
        } else if (G_levelId != 8 && chance < 0.12f) {
            SHOW_HELP("ht_vehicle_kill3", -0x195);
        }
    }
}
