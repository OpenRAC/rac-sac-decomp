/* SCRNOPTIONS_ShowDialog__Fv -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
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
        HUDDIAG_Show__FUiPcN21(3, D_L01_003A9020, GetStr__Fi(0x3D6), GetStr__Fi(0x2DC));
        HUDDIAG_ShowFor__FUi(10);
    } else if (D_L01_00263104 != 0) {
        int size = MEMCARDCLIENT_Get_Trc_FileSaveSize__Fv();

        sprintf(D_L01_003A9020, GetStr__Fi(0xB92), size);
        HUDDIAG_Show__FUiPcN21(3, D_L01_003A9020, GetStr__Fi(0x2DB), GetStr__Fi(0x2DC));
        HUDDIAG_ShowFor__FUi(10);
    } else if (G_listSaveFromHardcorePrompt) {
        HUDDIAG_Show__FUiPcN21(4, GetStr__Fi(0x3BD), GetStr__Fi(0x3BB), GetStr__Fi(0x3BE));
        HUDDIAG_ShowFor__FUi(10);
    } else if (G_listSaveFromGame) {
        CHEAT_Deactivate__FUi(7);
        HUDDIAG_Show__FUiPcN21(3, GetStr__Fi(0x645), GetStr__Fi(0x2DB), GetStr__Fi(0x2DC));
        HUDDIAG_ShowFor__FUi(10);
    } else {
        HUDDIAG_Show__FUiPcN21(3, GetStr__Fi(0x2D9), GetStr__Fi(0x2DA), GetStr__Fi(0x2DC));
    }
}
