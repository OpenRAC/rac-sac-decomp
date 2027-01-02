/* Level05CasinoController_MissionFailed__FP4Mobyb -- 424 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fails the casino mission once: explains that the disguise was recognised by the
 * mark or, when asked, plays one of three random shouts, then freezes the
 * controls, ends the mission and turns the camera to the moby that caused it.
 */

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
} Moby;

struct PLAYER;

extern Moby *D_L13_0025F1CC;
extern struct PLAYER *g_pActivePlayer;
extern char D_L13_0029A308[];
extern char D_L13_0029A328[];
extern char D_L13_0029A340[];
extern char D_L13_0029A358[];
extern int CLANK_IsDisguised__FP6PLAYER(struct PLAYER *player);
extern int HoloMonocleMark_AmITheMark__FP4Moby(Moby *moby);
extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int frames, int a3, int a4);
extern int rand(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void CLANK_MissionFailed__FP5CLANKP4Mobyi(struct PLAYER *clank, Moby *moby, int text);
extern int Level05CasinoController_SetCamFocusMoby__FP4Moby(Moby *moby);

/* Shows a help text even if it has been shown before. */
#define SHOW_HELP_AGAIN(text, id, frames)                               \
    {                                                                   \
        if (HUDHELP_WasShown__Fi(id))                                   \
            HUDHELP_ForgetHelpWasShown__Fi(id);                         \
        HUDHELP_showHelp__FPCciUibT3(text, id, frames, 0, 0);           \
    }

void Level05CasinoController_MissionFailed__FP4Mobyb(Moby *moby, int shout)
{
    if (D_L13_0025F1CC->phase != 2) {
        if (moby != 0 && CLANK_IsDisguised__FP6PLAYER(g_pActivePlayer) && HoloMonocleMark_AmITheMark__FP4Moby(moby)) {
            SHOW_HELP_AGAIN(D_L13_0029A308, -0xF6, 0xFFFFFFFF);
        } else if (shout) {
            float chance = rand() * (1.0f / 2147483648.0f);
            const char *text;
            int id;

            if (chance <= 1.0f / 3.0f) {
                text = D_L13_0029A328;
                id = -0xF3;
            } else if (chance <= 2.0f / 3.0f) {
                text = D_L13_0029A340;
                id = -0xF4;
            } else {
                text = D_L13_0029A358;
                id = -0xF5;
            }
            SHOW_HELP_AGAIN(text, id, 25);
        }
        CONTROLLER_SetActiveContext__FUi(0x1000);
        CLANK_MissionFailed__FP5CLANKP4Mobyi(g_pActivePlayer, 0, -1);
        Level05CasinoController_SetCamFocusMoby__FP4Moby(moby);
        D_L13_0025F1CC->phase = 2;
    }
}
