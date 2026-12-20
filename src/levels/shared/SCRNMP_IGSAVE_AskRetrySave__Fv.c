/* SCRNMP_IGSAVE_AskRetrySave__Fv -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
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

    text = GetStr__Fi(0xB42);
    first_option = GetStr__Fi(0x3BB);
    HUDDIAG_Show__FUiPcN21(3, text, first_option, GetStr__Fi(0x2DC));
    HUDDIAG_ShowFor__FUi(10);
}
