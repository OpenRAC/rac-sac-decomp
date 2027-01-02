/* SCRNOLDSAV_ShowDialog__Fv -- 104 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the prepared message with its two choices for a few frames while the
 * last memory card operation counts as aborted.
 */

extern char D_L01_003A9120[];

extern int MEMCARDCLIENT_IsAbortedStatus__Fb(int wait);
extern char *GetStr__Fi(int id);
extern void HUDDIAG_Show__FUiPcN21(unsigned int type, char *text, char *accept, char *cancel);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);

void SCRNOLDSAV_ShowDialog__Fv(void)
{
    if (MEMCARDCLIENT_IsAbortedStatus__Fb(1)) {
        HUDDIAG_Show__FUiPcN21(3, D_L01_003A9120, GetStr__Fi(0xA95), GetStr__Fi(0x71D));
        HUDDIAG_ShowFor__FUi(10);
    }
}
