/* CardTriviaEvent_PlayClankWrongVO__Fv -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets Clank comment on a wrong answer with one of two lines, chosen at
 * random. The line is shown even if it was shown before. The results of the two
 * help calls are not used.
 *
 * Adapted from rac-sac-decomp src/levels/15_highstakes/CardTriviaEvent2_PlayClankWrongVO__Fv.c.
 */

extern const char D_L15_00293DB8[];  /* "ht_got_spotted_uhoh" */
extern const char D_L15_00293DD0[];  /* "ht_got_spotted_ohno" */

extern int rand(void);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

/* Shows a help line even if it was shown before. */
#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_ForgetHelpWasShown__Fi(id); \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

static __inline__ int RandomInt(int count)
{
    return rand() % count;
}

void CardTriviaEvent_PlayClankWrongVO__Fv(void)
{
    if (RandomInt(2)) {
        SHOW_HELP(D_L15_00293DB8, -0x184);
    } else {
        SHOW_HELP(D_L15_00293DD0, -0x185);
    }
}
