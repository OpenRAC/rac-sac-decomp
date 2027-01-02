/* SCRNOPTIONS_ShowDialog__Fv -- 376 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the dialog of the options screen that fits the situation: an aborted
 * memory card access, too little free space, a save after the hardcore prompt,
 * a save from the game, or the plain question whether to quit.
 */

extern char D_L01_003A9020[];
extern int D_L01_00263104;
extern unsigned char G_listSaveFromHardcorePrompt;
extern unsigned char G_listSaveFromGame;

extern int MEMCARDCLIENT_IsAbortedStatus__Fb(int clear);
extern int MEMCARDCLIENT_Get_Trc_FileSaveSize__Fv(void);
extern char *GetStr__Fi(int id);
extern int sprintf(char *out, const char *format, ...);
extern void CHEAT_Deactivate__FUi(unsigned int cheat);
extern void HUDDIAG_Show__FUiPcN21(unsigned int type, char *text, char *accept, char *cancel);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);

void SCRNOPTIONS_ShowDialog__Fv(void)
{
    if (MEMCARDCLIENT_IsAbortedStatus__Fb(1)) {
        HUDDIAG_Show__FUiPcN21(3, D_L01_003A9020, GetStr__Fi(0xA95), GetStr__Fi(0x71D));
        HUDDIAG_ShowFor__FUi(10);
    } else if (D_L01_00263104 != 0) {
        int size = MEMCARDCLIENT_Get_Trc_FileSaveSize__Fv();

        sprintf(D_L01_003A9020, GetStr__Fi(0xBA3), size);
        HUDDIAG_Show__FUiPcN21(3, D_L01_003A9020, GetStr__Fi(0x71C), GetStr__Fi(0x71D));
        HUDDIAG_ShowFor__FUi(10);
    } else if (G_listSaveFromHardcorePrompt) {
        HUDDIAG_Show__FUiPcN21(4, GetStr__Fi(0xA7C), GetStr__Fi(0xA7A), GetStr__Fi(0xA7D));
        HUDDIAG_ShowFor__FUi(10);
    } else if (G_listSaveFromGame) {
        CHEAT_Deactivate__FUi(7);
        HUDDIAG_Show__FUiPcN21(3, GetStr__Fi(0xB0F), GetStr__Fi(0x71C), GetStr__Fi(0x71D));
        HUDDIAG_ShowFor__FUi(10);
    } else {
        HUDDIAG_Show__FUiPcN21(3, GetStr__Fi(0x71A), GetStr__Fi(0x71B), GetStr__Fi(0x71D));
    }
}
