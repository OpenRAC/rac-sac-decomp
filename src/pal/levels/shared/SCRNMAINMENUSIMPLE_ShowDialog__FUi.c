/* SCRNMAINMENUSIMPLE_ShowDialog__FUi -- 92 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * When given a non-zero string id, looks up three strings and shows them in
 * the HUD diagnostic dialog.
 */

extern char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(unsigned int kind, char *a, char *b, char *c);

void SCRNMAINMENUSIMPLE_ShowDialog__FUi(unsigned int id)
{
    char *title;
    char *body;
    char *footer;

    if (id != 0) {
        title = GetStr__Fi(id);
        body = GetStr__Fi(0x71B);
        footer = GetStr__Fi(0x71D);
        HUDDIAG_Show__FUiPcN21(3, title, body, footer);
    }
}
