/* SCRNMP_IGSAVE_NoCardRetryLastCommand__Fv -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up three localized strings, shows them in the HUD diagnostic
 * overlay, then shows the overlay for a short timed interval.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_0B7F70.c.
 */

extern char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(int mode, char *text, char *first_option, char *second_option);
extern void HUDDIAG_ShowFor__FUi(int frames);

void SCRNMP_IGSAVE_NoCardRetryLastCommand__Fv(void)
{
    char *title;
    char *first;
    char *second;

    title = GetStr__Fi(0xB41);
    first = GetStr__Fi(0x2DC);
    second = GetStr__Fi(0x2DC);
    HUDDIAG_Show__FUiPcN21(3, title, first, second);
    HUDDIAG_ShowFor__FUi(10);
}
