/* SCRNMP_IGSAVE_ShowRetryLastFailedCommand__Fv -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up three diagnostic strings and shows the retry prompt on the HUD
 * diagnostic channel for a fixed duration.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_0B7F70.c.
 */

extern char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(int channel, const char *line1, const char *line2, const char *line3);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);

void SCRNMP_IGSAVE_ShowRetryLastFailedCommand__Fv(void)
{
    char *title;
    char *body;

    title = GetStr__Fi(0xB93);
    body = GetStr__Fi(0x2DC);
    HUDDIAG_Show__FUiPcN21(3, title, body, GetStr__Fi(0x2DC));
    HUDDIAG_ShowFor__FUi(10);
}
