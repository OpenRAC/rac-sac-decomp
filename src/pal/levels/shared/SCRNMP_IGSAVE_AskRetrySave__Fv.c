/* SCRNMP_IGSAVE_AskRetrySave__Fv -- 96 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the save-retry prompt text in the diagnostic overlay for a fixed time.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_0B7F70.c.
 */
extern char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(unsigned int slot, char *text, char *first_option, char *second_option);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);

void SCRNMP_IGSAVE_AskRetrySave__Fv(void)
{
    char *text;
    char *first_option;

    text = GetStr__Fi(0xB53);
    first_option = GetStr__Fi(0xA7A);
    HUDDIAG_Show__FUiPcN21(3, text, first_option, GetStr__Fi(0x71D));
    HUDDIAG_ShowFor__FUi(10);
}
