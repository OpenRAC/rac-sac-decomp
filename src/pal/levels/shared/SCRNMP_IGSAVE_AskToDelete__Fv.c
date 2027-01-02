/* SCRNMP_IGSAVE_AskToDelete__Fv -- 188 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Formats the memory card save-size prompt and shows it as a HUD diagnostic.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_0B8030.c.
 */

extern int MEMCARDCLIENT_GetLastEstimatedFileSize__Fv(void);
extern int MEMCARDCLIENT_Get_Trc_FileSaveSize__Fv(void);
extern int MEMCARDCLIENT_IsMemcardInserted__Fb(int);
extern char *GetStr__Fi(int);
extern int sprintf(char *buf, const char *fmt, ...);
extern void HUDDIAG_Show__FUiPcN21(unsigned int mode, char *text, char *first_option, char *second_option);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);
extern char D_L01_003A8F20[];

void SCRNMP_IGSAVE_AskToDelete__Fv(void)
{
    unsigned int size;
    char *option;

    size = MEMCARDCLIENT_GetLastEstimatedFileSize__Fv();
    size = size == 0xFFFFFFFFu ? MEMCARDCLIENT_Get_Trc_FileSaveSize__Fv() : size;
    if (!MEMCARDCLIENT_IsMemcardInserted__Fb(0)) {
        size = MEMCARDCLIENT_Get_Trc_FileSaveSize__Fv();
    }
    sprintf(D_L01_003A8F20, GetStr__Fi(0xBA3), size);
    option = GetStr__Fi(0xA7A);
    HUDDIAG_Show__FUiPcN21(3, D_L01_003A8F20, option, GetStr__Fi(0x71D));
    HUDDIAG_ShowFor__FUi(10);
}
