/* SCRNMP_IGSAVE_AskRetrySaveFromAbortedDelete__Fv -- 96 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fetches three localised strings, shows them as a three-option diagnostic
 * prompt, then shows the diagnostic for a fixed time.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_0B7F70.c.
 */

extern char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(unsigned int mode, char *text, char *first, char *second);
extern void HUDDIAG_ShowFor__FUi(unsigned int seconds);

void SCRNMP_IGSAVE_AskRetrySaveFromAbortedDelete__Fv(void)
{
    char *h1;
    char *h2;
    char *h3;

    h1 = GetStr__Fi(0xB54);
    h2 = GetStr__Fi(0xA7A);
    h3 = GetStr__Fi(0x71D);
    HUDDIAG_Show__FUiPcN21(3, h1, h2, h3);
    HUDDIAG_ShowFor__FUi(10);
}
