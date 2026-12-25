/* Exit__24GCP_MegaBlasterFireStateP16GiantClankPlayer -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaving the mega-blaster fire state: shows the follow-up help message once and,
 * on level 5, switches the strafe workaround of the blaster off.
 * The result of the help call is not used.
 */

typedef struct GiantClankPlayer GiantClankPlayer;

extern int G_levelId;
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void GiantQwarkBlaster_strafeHackOff__Fv(void);

void Exit__24GCP_MegaBlasterFireStateP16GiantClankPlayer(void *self, GiantClankPlayer *player)
{
    if (!HUDHELP_IsHelpShowing__Fv() && !HUDHELP_WasShown__Fi(-0x30)) {
        HUDHELP_showHelp__FPCciUibT3(0, -0x30, 0xFFFFFFFF, 1, 0);
    }
    if (G_levelId == 5) {
        GiantQwarkBlaster_strafeHackOff__Fv();
    }
}
