/* OperaButterfly_UpdateType__FP8MobyType -- 180 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Repeats the help on butterflies every thirty seconds while there are any, and ends the
 * player's combo when the player stands on the ground.
 * The results of the two help calls are not used.
 */

typedef struct MobyType MobyType;

typedef struct PLAYER {
    char pad_000[0x264];
    unsigned int flags;             /* 0x264 */
} PLAYER;

extern unsigned int D_L18_002141E4;
extern float g_ob_help_timer;
extern unsigned int D_L18_002141EC;
extern PLAYER *g_pActivePlayer;

extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void OperaTicketManager_NotifyButterflyComboBroken__FUi(unsigned int count);

void OperaButterfly_UpdateType__FP8MobyType(MobyType *type)
{
    if (D_L18_002141E4 != 0) {
        g_ob_help_timer += 1.0f / 25.0f;
        if (g_ob_help_timer >= 30.0f) {
            HUDHELP_ForgetHelpWasShown__Fi(-0x89);
            HUDHELP_showHelp__FPCciUibT3(0, -0x89, 0xFFFFFFFF, 1, 0);
            g_ob_help_timer = 0.0f;
        }
    }
    if (g_pActivePlayer->flags & 2) {
        OperaTicketManager_NotifyButterflyComboBroken__FUi(D_L18_002141EC);
        D_L18_002141EC = 0;
    }
    D_L18_002141E4 = 0;
}
