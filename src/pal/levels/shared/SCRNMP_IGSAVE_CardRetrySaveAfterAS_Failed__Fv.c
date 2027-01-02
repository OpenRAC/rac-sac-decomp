/* SCRNMP_IGSAVE_CardRetrySaveAfterAS_Failed__Fv -- 112 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Formats the card retry message into a shared buffer and shows it on the
 * HUD diagnostic channel for a fixed duration.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_0B81E8.c.
 */

extern char D_L01_003A8F20[];
extern char *GetStr__Fi(int id);
extern int sprintf(char *s, const char *fmt, ...);
extern void HUDDIAG_Show__FUiPcN21(int channel, const char *line1, const char *line2, const char *line3);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);

void SCRNMP_IGSAVE_CardRetrySaveAfterAS_Failed__Fv(void)
{
    char *line2;

    sprintf(D_L01_003A8F20, GetStr__Fi(0xB46));
    line2 = GetStr__Fi(0x71D);
    HUDDIAG_Show__FUiPcN21(3, D_L01_003A8F20, line2, GetStr__Fi(0x71D));
    HUDDIAG_ShowFor__FUi(10);
}
