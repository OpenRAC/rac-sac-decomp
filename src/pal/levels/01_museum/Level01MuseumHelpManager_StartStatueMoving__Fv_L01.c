/* Level01MuseumHelpManager_StartStatueMoving__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Notes that the statue has started to move and shows the hint about climbing
 * it; if the follow-up message has not been shown yet, its timer is started.
 */

typedef struct MuseumHelpState {
    int takeDownFailed;                     /* 0x00 */
    int timer;                              /* 0x04 */
    char pad_08[8];
    unsigned char statueMoving;             /* 0x10 */
} MuseumHelpState;

typedef struct MuseumHelp {
    char pad_00[0x58];
    MuseumHelpState *state;                 /* 0x58 */
} MuseumHelp;

extern MuseumHelp *D_L01_0026C184;
extern const char D_L01_002A8470[];         /* "ht_museum_climb_statue" */
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int HUDHELP_WasShown__Fi(int id);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

void Level01MuseumHelpManager_StartStatueMoving__Fv(void)
{
    MuseumHelpState *state = D_L01_0026C184->state;

    state->statueMoving = 1;
    SHOW_HELP(D_L01_002A8470, -22);
    if (!HUDHELP_WasShown__Fi(-23)) {
        state->timer = 1000;
    }
}
