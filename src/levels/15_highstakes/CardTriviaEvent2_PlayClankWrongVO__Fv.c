/* CardTriviaEvent2_PlayClankWrongVO__Fv -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays one of two lines Clank says after a wrong answer, picked at random.
 */

extern int rand(void);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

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

void CardTriviaEvent2_PlayClankWrongVO__Fv(void)
{
    if (RandomInt(2)) {
        SHOW_HELP("ht_got_spotted_uhoh", -0x184);
    } else {
        SHOW_HELP("ht_got_spotted_ohno", -0x185);
    }
}
