/* KudzuHelp_AlertKudzuReflectedShot__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the player, once, that the kudzu is immune to the shot it reflected.
 */

#define HELP_KUDZU_IMMUNE (-0xA4)

#define SHOW_HELP(text, id, a3) do { \
    HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, a3, 0); \
} while (0)

extern const char D_L23_00242500[];

extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

void KudzuHelp_AlertKudzuReflectedShot__Fv(void)
{
    if (!HUDHELP_WasShown__Fi(HELP_KUDZU_IMMUNE))
        SHOW_HELP(D_L23_00242500, HELP_KUDZU_IMMUNE, 1);
}
